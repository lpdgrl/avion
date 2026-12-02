#ifndef AVION_CORE_RENDER_SUBSYSTEM_MATERIAL_DATA_H
#define AVION_CORE_RENDER_SUBSYSTEM_MATERIAL_DATA_H 1

#include <span>

#include <glm/glm.hpp>

#include "AvionEngineCore/core/material.hpp"

namespace avion::core::rendersubsystem::detail
{
  struct MaterialData
  {
    std::span<const material::Material::TextureHandler> diffuse_material;
    std::span<const material::Material::TextureHandler> specular_material;
    std::span<const material::Material::TextureHandler> emission_material;

    glm::vec3 color{0.729f, 0.729f, 0.729f};
    float shininess{};
    material::MaterialType type = material::MaterialType::kUnSpecified;
  };

} // namespace avion::core::rendersubsystem::detail

#endif
