#include "AvionEngineCore/core/RenderSubsystem/DecoratorRenderSubsystem.hpp"

#include "AvionEngineCore/api/backend/backend.hpp"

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
  auto PrepareItemToDraw(std::vector<scene::SceneItemRenderable> const& scene_items, 
    mdm::ModelManager &mm, txm::TextureManager const& tm, bcknd::Backend &backend, ResourceRenderSubsystem const& rrs) -> void
  {
    std::vector<detail::DrawData> draw_data;
    draw_data.reserve(scene_items.size());

    const auto& item_test = scene_items.front();
    detail::ViewData view_data{.view_matrix = item_test.view_matrix, .camera_position = item_test.camera_position};
    backend.SubmitViewData(view_data);

    for (auto& item : scene_items)
    {
      auto md = mm.GetModel(item.model_id);

      gfx::Model& model = md.value();

      auto& material = model.GetMaterial();
      draw_data.emplace_back(detail::DrawData{
        .transform = item.transform,
        .geometry_data{.gpu_resource = rrs.Get(item.model_id), .mesh_range = model.GetMeshRange()},
        .material_data{
          .diffuse_material{material.diffuse_texture.data(), material.diffuse_texture.size()},
          .specular_material{material.specular_texture.data(), material.specular_texture.size()},
          .emission_material{material.emission_texture.data(), material.emission_texture.size()},
          .color = material.color,
          .shininess = material.shininess
        }
      });


      // api::backend::detail::RenderItem render_item
      // {
      //   .render_item_option = std::to_underlying(api::backend::detail::RenderOption::kTextureMaterial),
      //   .view_matrix = item.view_matrix, // матрицу виду перед отрисовкой надо один раз передавать для кадра, а не с каждым entity!!
      //   .view_position = item.view_position, // тоже самое про позицию камеры
      //   .transform = item.transform,
      //   .model_handler{static_cast<std::uint32_t>(rrs.Get(item.model_id))},
      //   .mesh_range = model.GetMeshRange(),
      //   .diffuse_range = {model.GetMaterial().diffuse_texture.data(), model.GetMaterial().diffuse_texture.size()},
      //   .specular_range = {model.GetMaterial().specular_texture.data(), model.GetMaterial().specular_texture.size()},
      //   .is_material_override{}, // возможно что материалы тоже можно другим пассом проходить
      //   .material_diffuse_override{}, 
      //   .material_specular_override{},
      //   .light_src_renderable{}, // Это нужно убирать отсюда и освещение проходить отдельным пассом
      //   .render_state{}, // Рендер стейт нужно убирать отсюда
      //   .has_animation = model.HasAnimation(),
      //   .final_bones_matrices = model.GetAnimator().GetFinalBoneMatrices()
      // };
      // backend.SubmitRenderableItem(render_item)
    }
    backend.SubmitDrawData(draw_data);
  }
} // namespace avion::core::rendersubsystem