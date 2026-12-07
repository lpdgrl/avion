#include "AvionEngineCore/api/backend/backend.hpp"
#include "AvionEngineCore/core/material.hpp"
#include "AvionEngineCore/macro.h"

namespace avion::api::backend
{
  Backend::Backend(RenderAPI api, ResManager& resman, RenderStatistics& rnd_stat)
  : m_resman(resman)
  , m_api(api)
  , m_render_stat(rnd_stat)
  {

  }

  void Backend::Init(RenderState render_state)
  {
    AV_LOG_DEBUG("Backend::Init()");
    if (m_api == RenderAPI::kOpengl)
    {
      auto font_path = m_resman.GetResource<ResManager::FsPath>("dejavusans.ttf");
      if (!font_path.has_value())
      {
        assert(false);
      }
      m_renderer = std::make_unique<opengl::OpenglRenderer>(m_shader_storage);
      m_renderer->Init(render_state, font_path.value()->c_str());
      m_current_state = render_state;
      m_default_state = render_state;
    }
    else if (m_api == RenderAPI::kVulkan)
    {
      AV_LOG_TODO("Backend::Init(): Vulkan API plug!");
      return;
    }
    CompileAndLoadShaders();
  }

  void Backend::ApplyDefaultRenderState()
  {
    m_current_state = m_default_state;
    m_renderer->ApplyCurrentState(m_current_state);
  }

  Backend::ModelHandler Backend::CreateModel(CpuModelData& cpu_model_data)
  {
    ModelHandler handler;
    detail::MeshData data 
    {
      .vertices = std::as_bytes(std::span(cpu_model_data.vertices)),
      .vertices_size = cpu_model_data.vertices.size(),
      .indices = std::span(cpu_model_data.indices),
      .indices_size = cpu_model_data.indices.size(),
      .stride_size = sizeof(VertexModel),
      .offset_position = offsetof(VertexModel, position),
      .offset_normals = offsetof(VertexModel, normal),
      .offset_tex_coords = offsetof(VertexModel, tex_coords),
      .offset_bone_ids = offsetof(VertexModel, bone_ids),
      .offset_weights = offsetof(VertexModel, weights)
    };
    handler.id = m_renderer->CreateBuffer(data);
    return handler;
  }

  Backend::TextureHandler Backend::CreateTexture2D(const TextureData& data)
  {
    TextureHandler handle;
    handle.id = m_renderer->CreateTexture2D(
      {
        .color_channels = data.color_channels,
        .width = data.width,
        .height = data.height,
        .buffer{std::bit_cast<std::byte*>(data.buffer), data.buffer_size}
      }
    );

    return handle;
  }

  void Backend::CreateFrameBuffer(const std::string& name, float width, float height)
  {
    m_renderer->CreateFrameBuffer(name, width, height);
  }

  void Backend::BeginFrame()
  {
    if (m_is_dirty_state)
    {
      m_renderer->ApplyCurrentState(m_current_state);
      m_is_dirty_state = false;
    }
    m_renderer->PrepareDraw();
  }

  void Backend::EndFrame()
  {
    // AV_LOG_TODO("Backend::EndFrame(): TO DO NOTHING")
    Draw();
  }

  void Backend::UpdateFrame()
  {

  }

  auto Backend::SubmitDrawData(std::vector<DrawData>& draw_data) noexcept -> void
  {
    m_curr_frame.draw_data = std::move(draw_data);
  }

  auto Backend::SubmitViewData(ViewData view_data) noexcept -> void
  {
    m_curr_frame.view_data = view_data;
  }

  auto Backend::SubmitLightData(LightData& light_data) noexcept -> void
  {
    m_curr_frame.light_data = std::move(light_data);
  }

  void Backend::Draw()
  {
    m_renderer->SetViewMatrix(m_curr_frame.view_data.view_matrix);
    m_renderer->SetCameraPosition(m_curr_frame.view_data.camera_position);
    m_renderer->SetLightData(m_curr_frame.light_data);

    for (const auto& data : m_curr_frame.draw_data)
    {
      std::uint8_t render_option{}; 
      if (data.material_data.type == core::material::MaterialType::kTexture)
      {
        render_option |= detail::g_MaskRenderOption & std::to_underlying(detail::RenderOption::kTextureMaterial);
      }
      else if (data.material_data.type == core::material::MaterialType::kRegular)
      {
        render_option |= detail::g_MaskRenderOption & std::to_underlying(detail::RenderOption::kSolidColorMaterial);
      }
      
      m_renderer->SetMaterial(data.material_data, render_option);
      m_renderer->SetTransform(data.transform);
      m_renderer->SetAnimation(data.animation_data);

      m_renderer->DrawGeometry(data.geometry_data);
    }
  }

  auto Backend::DrawTiles(const std::vector<RenderItem2D>& items) -> void
  {
    for (const auto& item : items)
    {
      m_renderer->DrawItem2D(item);
    }
  }

  auto Backend::DrawText(const std::string& text, float x, float y, float scale, glm::vec3 color) -> void
  {
    m_renderer->DrawText(text, x, y, scale, color);
  }

  auto Backend::DrawOutliner(const RenderItem2D& item) noexcept -> void
  {
    if (auto* ptr = dynamic_cast<opengl::OpenglRenderer*>(m_renderer.get()))
    {
      ptr->DrawOutliner2D(item);
    }
  }

  auto Backend::ApplyRenderState(const RenderState& state) const noexcept -> void
  {
    m_renderer->ApplyCurrentState(state);
  }

  auto Backend::ReloadChangedShaders(const std::vector<EventChangedFiles>& events) noexcept -> void
  {
    if (events.empty())
    {
      AV_LOG_DEBUG(std::format("Backend::ReloadChangedShaders: vector of event changed files is empty"));
      return;
    }
    for (const auto& event : events)
    {
      std::string name_shader(event.path.filename());
      std::size_t pos = name_shader.find('.');
      if (pos == std::string::npos)
      {
        continue;
      }
      name_shader = name_shader.substr(0, pos);
      // AV_LOG_DEBUG("Backend::ReloadChangedShaders: " + name_shader);
      m_shader_storage.ReloadShader(name_shader, event.path);
    }
  }

  void Backend::CompileAndLoadShaders()
  {
    // TODO: Initialization shaders and register them
    std::string simple_light("simple_light");
    std::string model("model");
    std::string select_single_color("select_single_color");
    std::string select_single_model("select_single_model");
    std::string grass("grass");
    std::string normals("normals");
    std::string blocks("block");
    std::string text("text");
    std::string outliner("outliner");

    m_shader_storage.RegisterShader(
      blocks,
      m_resman.GetResource<ResManager::FsPath>("block.vert"),
      m_resman.GetResource<ResManager::FsPath>("block.frag")
    );

    m_shader_storage.RegisterShader(
      grass,
      m_resman.GetResource<ResManager::FsPath>("grass.vert"),
      m_resman.GetResource<ResManager::FsPath>("grass.frag")
    );

    m_shader_storage.RegisterShader(
      select_single_model,
      m_resman.GetResource<ResManager::FsPath>("select_single_model1.vert"),
      m_resman.GetResource<ResManager::FsPath>("select_single_model.frag")
    );

    m_shader_storage.RegisterShader(
      select_single_color,
      m_resman.GetResource<ResManager::FsPath>("select_single_color.vert"),
      m_resman.GetResource<ResManager::FsPath>("select_single_color.frag")
    );

    m_shader_storage.RegisterShader(
      model,
      m_resman.GetResource<ResManager::FsPath>("model.vert"),
      m_resman.GetResource<ResManager::FsPath>("model.frag")
    );

    m_shader_storage.RegisterShader(
      simple_light,
      m_resman.GetResource<ResManager::FsPath>("simple_light.vert"),
      m_resman.GetResource<ResManager::FsPath>("simple_light.frag")
    );

    m_shader_storage.RegisterShader(
      normals,
      m_resman.GetResource<ResManager::FsPath>("normals.vert"),
      m_resman.GetResource<ResManager::FsPath>("normals.frag")
    );

    m_shader_storage.RegisterShader(
      text,
      m_resman.GetResource<ResManager::FsPath>("text.vert"),
      m_resman.GetResource<ResManager::FsPath>("text.frag")
    );

    m_shader_storage.RegisterShader(
      outliner,
      m_resman.GetResource<ResManager::FsPath>("outliner.vert"),
      m_resman.GetResource<ResManager::FsPath>("outliner.frag")
    );
  }

  // Common state
  bool Backend::SetViewportState(ViewportState viewport) noexcept
  {
    if (viewport == m_current_state.viewport_state)
    {
      return false;
    }

    m_current_state.viewport_state = viewport;
    m_is_dirty_state = true;
    return m_is_dirty_state;
  }

  // Color buffer
  bool Backend::SetColorState(BackgroundColor bg_color) noexcept
  {
    if (bg_color == m_current_state.color_state)
    {
      return false;
    }

    m_current_state.color_state = bg_color;
    m_is_dirty_state = true;
    return true;
  }

  // Depth buffer
  bool Backend::SetDepthState(DepthState state) noexcept
  {
    if (state == m_current_state.depth_state)
    {
      return false;
    }

    m_current_state.depth_state = state;
    m_is_dirty_state = true;
    return m_is_dirty_state;
  }

  // Stencil buffer
  bool Backend::SetStencilState(StencilState state) noexcept
  {
    if (state == m_current_state.stencil_state)
    {
      return false;
    }

    m_current_state.stencil_state = state;
    m_is_dirty_state = true;
    return m_is_dirty_state;
  }

  // Blending state
  bool Backend::SetBlendingState(BlendState state) noexcept
  {
    if (state == m_current_state.blend_state)
    {
      return false;
    }

    m_current_state.blend_state = state;
    m_is_dirty_state = true;
    return m_is_dirty_state;
  }

  std::string Backend::GetNameApi() const noexcept
  {
    return detail::ApiToString(m_api);
  }

  auto Backend::SetOrthoProjection(const detail::OrthoProjection& ortho) const noexcept -> void
  {
    m_renderer->SetOrthoProjection(ortho);
  }

  auto Backend::SetPerspectiveProjection(detail::PerspectiveProjection perspective) noexcept -> void
  {
    m_renderer->SetPerspectiveProjection(perspective);
  }
} // namespace avion::api::backend

namespace avion::api::backend::detail
{

  std::string ApiToString(RenderAPI api) noexcept
  {
    std::string str_api;
    switch (api)
    {
      case RenderAPI::kOpengl:
      {
        str_api.append("Opengl");
        break;
      }
      case RenderAPI::kVulkan:
      {
        str_api.append("Vulkan");
        break;
      }
      case RenderAPI::kUnknown:
      {
        str_api.append("Unknown");
        break;
      }
    }
    return str_api;
  }

} // namespace avion::api::backend::detail
