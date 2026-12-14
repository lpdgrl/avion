#include "AvionEngineCore/core/RenderSubsystem/DecoratorRenderSubsystem.hpp"

#include "AvionEngineCore/api/backend/backend.hpp"
#include "AvionEngineCore/renderer/scene_renderer.hpp"

#include "AvionEngineCore/core/scene.hpp"
#include "AvionEngineCore/core/ModelManager/ModelManager.hpp"
#include "AvionEngineCore/core/ModelManager/ModelData.hpp"

#include "AvionEngineCore/core/TextureManager/TextureManager.hpp"
#include "AvionEngineCore/core/material.hpp"

#include "AvionEngineCore/core/resource_manager.hpp"

#include "AvionEngineCore/api/backend/RenderItem.hpp"

#include "AvionEngineCore/core/RenderSubsystem/FrameData/DrawData.hpp"
#include "AvionEngineCore/core/RenderSubsystem/FrameData/LightData.hpp"
#include "AvionEngineCore/core/RenderSubsystem/FrameData/ViewData.hpp"

namespace avion::core::rendersubsystem
{

  auto UpdateAnimation(const float dt, std::vector<scene::SceneItemRenderable> const& items, mdm::ModelManager& mm) -> void
  {
    for (const auto& item : items)
    {
      if (auto md = mm.GetModel(item.model_id); md.has_value())
      {
        gfx::Model& model = md.value();
        if (model.HasAnimation())
        {
          auto& animator = model.GetAnimator();
          animator.UpdateAnimation(dt);
        }
      }
    }
  }

  auto SubmitDrawData(std::vector<scene::SceneItemRenderable> const& scene_items, 
    mdm::ModelManager &mm, bcknd::Backend &backend, ResourceRenderSubsystem const& rrs) -> void
  {
    std::vector<detail::DrawData> draw_data;
    draw_data.reserve(scene_items.size());

    for (auto& item : scene_items)
    {
      auto md = mm.GetModel(item.model_id);
      
      detail::AnimationData animation_data;

      gfx::Model& model = md.value();
      if (model.HasAnimation())
      {
        const auto& animator = model.GetAnimator();
        animation_data.has_animation = true; 
        animation_data.bones_matrices = std::move(animator.GetFinalBoneMatrices());
      }

      const material::Material *material = (item.material_override.has_value()) ? &item.material_override.value() : &model.GetMaterial();      

      draw_data.emplace_back(detail::DrawData{
        .transform = item.transform,
        .geometry_data{.gpu_resource = rrs.Get(item.model_id), .mesh_range = model.GetMeshRange()},
        .material_data{
          .diffuse_material{material->diffuse_texture.data(), material->diffuse_texture.size()},
          .specular_material{material->specular_texture.data(), material->specular_texture.size()},
          .emission_material{material->emission_texture.data(), material->emission_texture.size()},
          .color = material->color,
          .shininess = material->shininess,
          .type = material->type
        },
        .animation_data = std::move(animation_data)
      });
    }
    backend.SubmitDrawData(draw_data);
  }
  auto SubmitCameraData(core::Scene const& scene, bcknd::Backend &backend) -> void
  {
    auto camera_data = scene.GetCameraData();
    backend.SubmitViewData({.view_matrix = camera_data.view_matrix, .camera_position = camera_data.position});
  }

  auto SubmitLightData(std::vector<core::scene::LightItem> const& light_items, bcknd::Backend& backend) -> void
  {
    detail::LightData light_data; 
    for (const auto& light_variant : light_items)
    {
      std::visit([&backend, &light_data] (auto&& value) {
        using ValueType = std::remove_const_t<std::remove_cvref_t<decltype(value)>>;
        
        if constexpr (std::is_same_v<light::DirectionalLight, ValueType>)
        {
          light_data.directional_light.emplace_back(value);
        }
        else if constexpr (std::is_same_v<light::PointLight, ValueType>)
        {
          light_data.point_light.emplace_back(value);
        }
        else if constexpr (std::is_same_v<light::SpotLight, ValueType>)
        {;
          light_data.spot_light.emplace_back(value);
        }
      }, light_variant);
    }
    backend.SubmitLightData(light_data);
  }
} // namespace avion::core::rendersubsystem