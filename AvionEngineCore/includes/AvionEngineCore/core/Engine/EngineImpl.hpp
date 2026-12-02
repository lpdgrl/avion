#include <filesystem>

#include "AvionEngineCore/core/engine.hpp"

#include "AvionEngineCore/core/scene.hpp"
#include "AvionEngineCore/core/profiler.hpp"

#include "AvionEngineCore/renderer/scene_renderer.hpp"

#include "AvionEngineCore/api/backend/backend.hpp"

#include "AvionEngineCore/core/window.hpp"
#include "AvionEngineCore/core/ModelManager/ModelManager.hpp"
#include "AvionEngineCore/core/TextureManager/TextureManager.hpp"

#include "AvionEngineCore/api/backend/IRenderApp.hpp"

#include "AvionEngineCore/core/Common/EventQueue.hpp"

#include "AvionEngineCore/core/ResourceManager/FileWatcher.hpp"
#include "AvionEngineCore/core/ResourceManager/AssetSystem.hpp"

#include "AvionEngineCore/core/RenderSubsystem/ResourceRenderSubsystem.hpp"

#include "AvionEngineCore/core/SceneSubsystem/SceneWrapper.hpp"

namespace fs = std::filesystem;

namespace avion::core::engine
{
  static const char* root_path = "/home/lpdgrl/Project/code/avion/assets";
  struct Engine::EngineImpl
  {
    static constexpr int kObjectsCreate = 1000;
    
    using EntityID = std::uint64_t;
    
    template <typename T>
    using UPtr = std::unique_ptr<T>;

    using Backend             = api::backend::Backend;
    using RenderAPI           = api::backend::detail::RenderAPI;
    using ResManager          = resman::ResourceManager;

    using SceneRenderer       = gfx::SceneRenderer;
    using SceneWrapper        = scene::SceneWrapper;

    using Window              = core::Window;
    using ModelManager        = core::modelmanager::ModelManager;
    using TextureSource       = core::modelmanager::detail::TextureSource;
    using TextureManager      = core::texturemanager::TextureManager;

    using IRenderApp          = core::common::IRenderApp;
    using RenderAppContainer  = std::vector<UPtr<IRenderApp>>;

    using EventQueue          = core::common::EventQueue;

    using FileWatcher         = core::resman::filewatcher::FileWatcher;
    using AssetSystem         = core::resman::AssetSystem;

    using Controller          = avion::controller::Controller;

    using ResourceRenderSubsystem = core::rendersubsystem::ResourceRenderSubsystem;
    
    EngineImpl();
    EngineImpl(const EngineImpl& other) = delete;
    EngineImpl(EngineImpl&& other) = delete;

    EngineImpl& operator=(const EngineImpl& rhs) = delete;
    EngineImpl& operator=(EngineImpl&& rhs) = delete;

    ~EngineImpl();
    
    // TODO: NOW IT ISN'T SAFE THREAD
    // EventManager        m_event_manager;
    
    AssetSystem         m_asset_system;
    TextureManager      m_texture_manager;
    ModelManager        m_model_manager;
    UPtr<ResManager>    m_resman;
    Scene               m_scene;
    Profiler            m_profiler;
    UPtr<Window>        m_window;
    UPtr<Backend>       m_backend;
    UPtr<SceneRenderer> m_scene_renderer;
    EventQueue          m_event_queue;
    FileWatcher         m_file_watcher;

    ResourceRenderSubsystem m_resource_rs;

    RenderAppContainer m_render_app_container;

    std::string         m_version_engine = "0.0.1";
    bool                m_is_running = false;

    // *************************************************
    // *****************               ***************** 
    // *****************      INIT     ***************** 
    // *****************               ***************** 
    // ************************************************* 

    void InitImpl();
    void RunImpl();
    void RenderImpl();
    void ShutdownImpl();

    void AddRenderAppImpl(std::unique_ptr<IRenderApp>&& u_ptr);


    // *************************************************
    // *****************               ***************** 
    // ***************** SCENE CONTROL ***************** 
    // *****************               ***************** 
    // ************************************************* 

    AV_ATTR_NODISCARD 
    auto AddEntityToSceneImpl(std::string_view name) -> EntityID;
    AV_ATTR_NODISCARD
    auto AddEntityToSceneImpl(std::string_view name, const std::vector<TextureSource>& textures) -> EntityID;

    AV_ATTR_NODISCARD
    auto RemoveEntityFromSceneImpl(EntityID id) -> bool;

    auto SaveSceneToJsonImpl() -> void;
    auto LoadSceneFromJsonImpl(const std::string& name) -> void;

    auto GetSceneWrapperImpl() -> SceneWrapper;


    // *************************************************
    // *****************               ***************** 
    // *****************  PUBLIC API   ***************** 
    // *****************               ***************** 
    // ************************************************* 

    ResManager&     GetResourceManagerImpl();
    SceneRenderer&  GetSceneRendererImpl();
    Profiler&       GetProfilerImpl();
    Scene&          GetSceneImpl();
    Window&         GetWindowImpl() noexcept;
    Backend&        GetBackendImpl();
    TextureManager& GetTextureManagerImpl() noexcept;
    ModelManager&   GetModelManagerImpl() noexcept;
    Controller&     GetControllerImpl() noexcept;
    auto            GetAssetSystem() noexcept -> AssetSystem&;

    private:
      void LoopImpl();
      void ProcessEventsImpl() noexcept;

      AV_ATTR_NODISCARD
      auto IsPrimitiveType(std::string_view name) const noexcept -> bool;
      AV_ATTR_NODISCARD
      auto GetPrimitiveType(std::string_view name) const noexcept -> modelmanager::detail::PrimitiveType;

    // *** PREPARE RESOURCE ***
      AV_ATTR_NODISCARD
      auto LoadResource(std::string_view name) -> std::uint64_t; 
      AV_ATTR_NODISCARD
      auto LoadResource(std::string_view name, modelmanager::detail::PrimitiveType type) -> std::uint64_t;
      AV_ATTR_NODISCARD
      auto LoadResource(std::string_view name, modelmanager::detail::PrimitiveType type, const std::vector<TextureSource>& raw_texture) 
        -> std::uint64_t;
  };
}