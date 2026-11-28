#include "AvionEngineCore/renderer/scene_renderer.hpp"
#include "AvionEngineCore/core/resource_manager.hpp"
#include "AvionEngineCore/core/LightSubsystem/Light.hpp"

namespace avion::gfx {

    SceneRenderer::SceneRenderer(core::Scene& scene)
    : m_scene(scene)
    {

    }

    SceneRenderer::~SceneRenderer() {
        AV_LOG_INFO("SceneRenderer::~SceneRenderer: SceneRenderer is destroyed");
    }

    void SceneRenderer::Init(int width, int height) {
      AV_LOG_TODO("SceneRenderer::Init(int width, int height): TO DO NOTHING")
    }

    auto SceneRenderer::GetDrawItems(core::Scene const& scene) -> std::vector<SceneItemRenderable>
    {
      const auto& entities = scene.GetEntities();
      std::vector<SceneItemRenderable> scene_items;
      scene_items.reserve(entities.size());

      for (const auto& entity : entities)
      {
        SceneItemRenderable item
        {
          .model_id = scene.GetModelID(entity.entity_id).value_or(0),
          .transform = entity.transform,
          .material_override = entity.material_override
        };
        scene_items.emplace_back(std::move(item));
      }
      return scene_items;
    }

    auto SceneRenderer::GetLightItems(core::Scene& scene) -> std::vector<LightItem>
    {
      std::vector<LightItem> light_items;
      auto point_light = scene.GetAttributes<core::light::PointLight>();
      auto directional_light = scene.GetAttributes<core::light::DirectionalLight>();
      auto spot_light = scene.GetAttributes<core::light::SpotLight>();
      std::size_t number_light_items = point_light.size() + directional_light.size() + spot_light.size();
      light_items.reserve(number_light_items);

      for (const auto& ref : directional_light)
      {
        auto& light = ref.get();
        light_items.emplace_back(LightItem{light});
      }

      for (const auto& ref : point_light)
      {
        auto& light = ref.get();
        light_items.emplace_back(LightItem{light});
      }

      for (const auto& ref : spot_light)
      {
        auto& light = ref.get();
        light_items.emplace_back(LightItem{light});
      }

      return light_items;
    }
} // namespace avion::gfx
