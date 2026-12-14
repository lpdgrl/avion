#ifndef AVION_CORE_RENDER_SUBSYSTEM_LIGHT_DATA_H
#define AVION_CORE_RENDER_SUBSYSTEM_LIGHT_DATA_H 1

#include <vector>

#include "AvionEngineCore/core/LightSubsystem/Light.hpp"
#include "AvionEngineCore/api/backend/RenderItem.hpp"

namespace avion::core::rendersubsystem::detail
{
  struct LightData
  {;
    std::vector<light::DirectionalLight> directional_light;
    std::vector<light::PointLight> point_light;
    std::vector<light::SpotLight> spot_light;
  };

} // namespace avion::core::rendersubsystem::detail

#endif
