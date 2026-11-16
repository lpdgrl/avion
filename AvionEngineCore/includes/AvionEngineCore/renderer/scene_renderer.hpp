#pragma once 

#include <functional>
#include <vector>

#include "AvionEngineCore/core/scene.hpp"
#include "AvionEngineCore/api/backend/backend.hpp"
#include "AvionEngineCore/core/Animation/Animator.hpp"
#include "AvionEngineCore/core/SceneSubsystem/SceneItemRenderable.hpp"

namespace avion::gfx {

  class SceneRenderer {
  public:
    using ModelHandler        = api::backend::Backend::ModelHandler;
    using RenderItem          = api::backend::Backend::RenderItem;
    using GpuLightSource      = api::backend::Backend::LightSource;
    using Backend             = api::backend::Backend;
    using SceneItemRenderable = core::scene::SceneItemRenderable;

    using BackendCallback     = std::function<void(const RenderItem& render_item)>;
    using WindowCallback      = std::function<float()>;

    SceneRenderer() = delete;
    SceneRenderer(core::Scene& scene, core::resman::ResourceManager& resman);

    SceneRenderer(const SceneRenderer& other) = delete;
    SceneRenderer(SceneRenderer&& other) = delete;

    SceneRenderer& operator=(const SceneRenderer& other) = delete;
    SceneRenderer& operator=(SceneRenderer&& other) = delete;
    
    ~SceneRenderer();

    void Init(int width, int height);
    void SetBackendCallback(BackendCallback callback);
    void SetWindowCallback(WindowCallback callback);
    auto PrepareEntitiesToRender(core::Scene const& scene) -> std::vector<SceneItemRenderable>;
    void PrepareRenderItems() noexcept;
    void PrepareLightItems(std::vector<GpuLightSource>& light_items)  noexcept;

  private:
    core::Scene& m_scene;
    core::resman::ResourceManager&  m_resman;
    BackendCallback m_cb_backend;
    WindowCallback m_cb_window;
  };
  
} // namespace avion::gfx

