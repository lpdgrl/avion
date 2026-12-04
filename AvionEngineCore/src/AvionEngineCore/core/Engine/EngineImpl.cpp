#include "AvionEngineCore/core/Engine/EngineImpl.hpp"
#include "AvionEngineCore/core/RenderSubsystem/DecoratorRenderSubsystem.hpp"

namespace avion::core::engine
{
  Engine::EngineImpl::EngineImpl()
  : m_asset_system(root_path)
  , m_resman(std::make_unique<ResManager>(std::filesystem::canonical("/proc/self/exe").c_str()))
  , m_scene(kObjectsCreate)
  , m_scene_renderer(std::make_unique<SceneRenderer>(m_scene))
  , m_window(std::make_unique<Window>("Sandbox", 1920, 1080, m_profiler, m_scene.GetCameraProxy()))
  , m_backend(std::make_unique<Backend>(RenderAPI::kOpengl, *m_resman.get(), m_profiler.render_state.render_stat))
  , m_file_watcher(m_event_queue, *m_resman.get())
  , m_resource_rs(m_asset_system)
  {
    AV_LOG_INFO("Running avion engine v. " + m_version_engine);
  }

  Engine::EngineImpl::~EngineImpl()
  {
    ShutdownImpl();
  }

  void Engine::EngineImpl::InitImpl()
  {
    using namespace api::backend::detail;

    auto [width_w, height_w] = m_window->GetSize();
    Backend::RenderState render_state{
      .depth_state{.enabled = true, .depth_mask = true, .depth_func = CompareFunc::Less},
      .stencil_state{.enabled = true, .stencil_ref = 1, .stencil_func_mask = 0xFF },
      .blend_state{.enabled = true, .blend_source_factor = BlendingFunc::SourceAlpha, .blend_destination_factor = BlendingFunc::OneMinusSourceAlpha},
      .viewport_state{0, 0, static_cast<std::size_t>(width_w), static_cast<std::size_t>(height_w)},
      .color_state{0.0f, 0.0f, 0.0f, 1.f},
    };

    m_window->Init();
    m_backend->Init(render_state);

    m_scene_renderer->Init(width_w, height_w);
  }

  void Engine::EngineImpl::RenderImpl()
  {
    m_backend->BeginFrame();
    for (auto& app_item : m_render_app_container)
    {
      app_item->Render();
    }
  
    auto scene_items = m_scene_renderer->GetDrawItems(m_scene);
    auto light_data = m_scene_renderer->GetLightItems(m_scene);

    rendersubsystem::SubmitDrawData(scene_items, 
      m_model_manager, *m_backend, m_resource_rs);

    rendersubsystem::SubmitCameraData(m_scene, *m_backend);
    rendersubsystem::SubmitLightData(light_data, *m_backend);
    
    m_backend->EndFrame();
  }

  void Engine::EngineImpl::RunImpl()
  {
    LoopImpl();
  }

  void Engine::EngineImpl::ShutdownImpl()
  {
    AV_LOG_TODO("Engine::Shutdown(): TO DO NOTHING!")
  }

  void Engine::EngineImpl::AddRenderAppImpl(std::unique_ptr<IRenderApp>&& u_ptr)
  {
    m_render_app_container.emplace_back(std::move(u_ptr));
  }

  Engine::EngineImpl::ResManager& Engine::EngineImpl::GetResourceManagerImpl()
  {
    return *m_resman.get();
  }

  Engine::EngineImpl::SceneRenderer& Engine::EngineImpl::GetSceneRendererImpl()
  {
    return *m_scene_renderer.get();
  }

  Scene& Engine::EngineImpl::GetSceneImpl()
  {
    return m_scene;
  }

  Profiler& Engine::EngineImpl::GetProfilerImpl()
  {
    return m_profiler;
  }

  Engine::EngineImpl::Backend& Engine::EngineImpl::GetBackendImpl() 
  { 
    return *m_backend.get(); 
  }

  Engine::EngineImpl::ModelManager& Engine::EngineImpl::GetModelManagerImpl() noexcept
  {
    return m_model_manager;
  }

  auto Engine::EngineImpl::GetSceneWrapperImpl() -> SceneWrapper
  {
    return SceneWrapper(m_scene);
  }

  auto Engine::EngineImpl::GetAssetSystem() noexcept -> AssetSystem&
  {
    return m_asset_system;
  }

  void Engine::EngineImpl::LoopImpl()
  {
    while(!m_window->WindowShouldClose())
    {
      m_window->DeltaTimeUpdate();
      ProcessEventsImpl();

      RenderImpl();
      
      m_window->FramePerSecond();
      m_window->SwapBuffers();
      m_window->PollEvents();
      m_window->ProcessEvents();
    }
  }

  Engine::EngineImpl::Window& Engine::EngineImpl::GetWindowImpl() noexcept
  {
    return *m_window.get();
  }

  Engine::EngineImpl::TextureManager& Engine::EngineImpl::GetTextureManagerImpl() noexcept
  {
    return m_texture_manager;
  }

  void Engine::EngineImpl::ProcessEventsImpl() noexcept
  {
    auto result = m_event_queue.Consume();
    if (!result.has_value())
    {
      return;
    }

    auto& events = result.value();
    for (const auto& event : events)
    {
      AV_LOG_DEBUG(std::format("Engine::ProcessEvents: File {} is changed", event.path.c_str()));
    }
    m_backend->ReloadChangedShaders(events);
  }

  auto Engine::EngineImpl::AddEntityToSceneImpl(std::string_view name) -> EntityID
  {
    if (m_model_manager.Contains(name))
    {
      auto result = m_model_manager.GetModelID(name); 
      assert(result && "Engine::EngineImpl::AddEntityToSceneImpl");

      if (result.has_value())
      {
        auto res = m_scene.CreateEntity(name, result.value());
        return res;
      }
    }

    std::uint64_t model_id{};
    std::uint64_t entity_id{};

    if (IsPrimitiveType(name))
    {
      model_id = LoadResource(name, GetPrimitiveType(name));
      auto res = m_scene.CreateEntity(name, model_id);
      return res;
    }

    model_id = LoadResource(name);
    entity_id = m_scene.CreateEntity(name, model_id);
    return entity_id;
  }

  // Add entity with user texture
  auto Engine::EngineImpl::AddEntityToSceneImpl(std::string_view name, const std::vector<TextureSource>& textures) -> EntityID
  {
    if (m_model_manager.Contains(name))
    { 
      auto result = m_model_manager.GetModelID(name); 
      assert(result && "Engine::EngineImpl::AddEntityToSceneImpl");

      if (result.has_value())
      {
        // PrepareMaterial
        material::Material material_override = std::move(m_resource_rs.LoadTextures(textures, m_texture_manager, *m_backend));
        std::uint64_t model_id = result.value();
        std::uint64_t entiy_id = m_scene.CreateEntity(name, model_id, material_override);
        return entiy_id;
      }
      std::unreachable();
    }

    std::uint64_t model_id{};
    std::uint64_t entity_id{};

    if (IsPrimitiveType(name))
    {
      model_id = LoadResource(name, GetPrimitiveType(name), textures);
      entity_id = m_scene.CreateEntity(name, model_id);
      return entity_id;
    }
    std::unreachable();
  }

  auto Engine::EngineImpl::RemoveEntityFromSceneImpl(EntityID id) -> bool
  {
    return m_scene.RemoveEntity(id);
  }

  auto Engine::EngineImpl::IsPrimitiveType(std::string_view name) const noexcept -> bool
  {
    using namespace std::literals;
    if (name == "cube"sv || name == "plane"sv || name == "pyramid"sv)
    {
      return true;
    }
    return false;
  }
  
  auto Engine::EngineImpl::GetPrimitiveType(std::string_view name) const noexcept -> modelmanager::detail::PrimitiveType
  {
    using PrimitiveType = modelmanager::detail::PrimitiveType;
    using namespace std::literals;

    if (name == "cube"sv)
    {
      return PrimitiveType::kCube;
    }
    else if (name == "plane"sv)
    {
      return PrimitiveType::kPlane;
    }
    else if (name == "pyramid"sv)
    {
      return PrimitiveType::kPyramid;
    }
    std::unreachable();
  }

  auto Engine::EngineImpl::LoadResource(std::string_view name_resource) -> std::uint64_t
  {
    using FsPath = resman::ResourceManager::FsPath;
    
    std::uint64_t model_id = m_resource_rs.PrepareResource(name_resource, *m_backend, m_model_manager, m_texture_manager);
    assert(!(model_id <= 0) && "Engine::EngineImpl::LoadResource: model id <= 0");
    return model_id;
  }

  auto Engine::EngineImpl::LoadResource(std::string_view name, modelmanager::detail::PrimitiveType type) -> std::uint64_t
  {
    using PrimitiveType = modelmanager::detail::PrimitiveType;

    std::uint64_t model_id = m_resource_rs.PrepareResource(name, *m_backend, m_model_manager, m_texture_manager, type);
    assert(!(model_id <= 0) && "Engine::EngineImpl::LoadResource: model id <= 0");
    return model_id;
  }

  auto Engine::EngineImpl::LoadResource(std::string_view name, modelmanager::detail::PrimitiveType type, 
    const std::vector<TextureSource>& textures) -> std::uint64_t
  {
    using aiPrimitiveType = modelmanager::detail::PrimitiveType;

    std::uint64_t model_id = m_resource_rs.PrepareResource(name, *m_backend, m_model_manager, m_texture_manager, type, textures);
    assert(!(model_id <= 0) && "Engine::EngineImpl::LoadResource: model id <= 0");
    return model_id;
  }

  auto Engine::EngineImpl::SaveSceneToJsonImpl() -> void
  {
    AV_ATTR_MAYBE_UNUSED auto result = m_scene.Export();
  }

  auto Engine::EngineImpl::LoadSceneFromJsonImpl(const std::string& name) -> void
  {
    AV_ATTR_MAYBE_UNUSED auto result = m_scene.Import();
  }

  Engine::EngineImpl::Controller& Engine::EngineImpl::GetControllerImpl() noexcept
  {
    return m_window->GetController();
  }
}