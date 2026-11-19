#ifndef AVION_CORE_SCENE_SUBSYSTEM_SCENE_ITEM_RENDERABLE_H
#define AVION_CORE_SCENE_SUBSYSTEM_SCENE_ITEM_RENDERABLE_H 1

#include <optional>

#include "AvionEngineCore/renderer/transform.hpp"
#include "AvionEngineCore/core/material.hpp"

namespace avion::core::scene
{

  struct SceneItemRenderable
  {
    using ModelID  = std::uint64_t;
    using Material = core::material::Material;

    ModelID                 model_id{};
    gfx::Transform          transform;
    std::optional<Material> material_override;
    glm::mat4 view_matrix{};
    glm::vec3 camera_position{};
  };
} // namespace avion::core::scene

#endif