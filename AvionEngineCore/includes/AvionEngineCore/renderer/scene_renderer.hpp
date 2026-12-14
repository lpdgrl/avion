#pragma once 

#include <vector>

#include "AvionEngineCore/core/scene.hpp"
#include "AvionEngineCore/core/Animation/Animator.hpp"

#include "AvionEngineCore/core/SceneSubsystem/SceneItemRenderable.hpp"

namespace avion::gfx {

  class SceneRenderer {
  public:
    using SceneItemRenderable = core::scene::SceneItemRenderable;
    using LightItem           = core::scene::LightItem;

    SceneRenderer() = delete;
    SceneRenderer(core::Scene& scene);

    SceneRenderer(const SceneRenderer& other) = delete;
    SceneRenderer(SceneRenderer&& other) = delete;

    SceneRenderer& operator=(const SceneRenderer& other) = delete;
    SceneRenderer& operator=(SceneRenderer&& other) = delete;
    
    ~SceneRenderer();

    void Init(int width, int height);
    auto GetDrawItems(core::Scene const& scene) -> std::vector<SceneItemRenderable>;
    auto GetLightItems(core::Scene& scene) -> std::vector<LightItem>;

  private:
    core::Scene& m_scene;
  };
  
} // namespace avion::gfx

