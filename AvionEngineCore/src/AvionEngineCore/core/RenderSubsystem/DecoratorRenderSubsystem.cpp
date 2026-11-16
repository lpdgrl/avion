#include "AvionEngineCore/core/RenderSubsystem/DecoratorRenderSubsystem.hpp"

#include "AvionEngineCore/api/backend/backend.hpp"

#include "AvionEngineCore/core/ModelManager/ModelManager.hpp"
#include "AvionEngineCore/core/ModelManager/ModelData.hpp"

#include "AvionEngineCore/core/TextureManager/TextureManager.hpp"
#include "AvionEngineCore/core/material.hpp"

#include "AvionEngineCore/core/resource_manager.hpp"

#include "AvionEngineCore/api/backend/RenderItem.hpp"

namespace avion::core::rendersubsystem
{
  auto PrepareItemToDraw(std::vector<scene::SceneItemRenderable> const& scene_items, 
    mdm::ModelManager &mm, txm::TextureManager const& tm, bcknd::Backend &backend, ResourceRenderSubsystem const& rrs) -> void
  {
    for (auto& item : scene_items)
    {
      auto md = mm.GetModel(item.model_id);
      if (!md.has_value())
      {
        continue;
      }

      gfx::Model& model = md.value();
      
      api::backend::detail::RenderItem render_item
      {
        .render_item_option = std::to_underlying(api::backend::detail::RenderOption::kTextureMaterial),
        .view_matrix = item.view_matrix,
        .view_position = item.view_position,
        .transform = item.transform,
        .model_handler{rrs.Get(item.model_id)},
        .mesh_range = model.GetMeshRange(),
        .diffuse_range = {model.GetMaterial().diffuse_texture.data(), model.GetMaterial().diffuse_texture.size()},
        .specular_range = {model.GetMaterial().specular_texture.data(), model.GetMaterial().specular_texture.size()},
        .is_material_override{},
        .material_diffuse_override{},
        .material_specular_override{},
        .light_src_renderable{},
        .render_state{},
        .has_animation = model.HasAnimation(),
        .final_bones_matrices = model.GetAnimator().GetFinalBoneMatrices()
      };
      backend.SubmitRenderableItem(render_item);
    }
  }
} // namespace avion::core::rendersubsystem