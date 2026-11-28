#ifndef AVION_CORE_SCENE_SUBSYSTEM_SCENE_ITEM_RENDERABLE_H
#define AVION_CORE_SCENE_SUBSYSTEM_SCENE_ITEM_RENDERABLE_H 1

#include <optional>
#include <variant>

#include "AvionEngineCore/renderer/transform.hpp"
#include "AvionEngineCore/core/material.hpp"
#include "AvionEngineCore/core/LightSubsystem/Light.hpp"

namespace avion::core::scene
{
  struct SceneItemRenderable
  {
    using ModelID  = std::uint64_t;
    using Material = core::material::Material;

    ModelID                 model_id{};
    gfx::Transform          transform;
    std::optional<Material> material_override;
  };

  using LightItem = std::variant<std::monostate, core::light::DirectionalLight, core::light::PointLight, core::light::SpotLight>;
} // namespace avion::core::scene

#endif