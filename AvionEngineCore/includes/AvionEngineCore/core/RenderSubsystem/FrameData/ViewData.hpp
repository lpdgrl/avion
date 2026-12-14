#ifndef AVION_CORE_RENDER_SUBSYSTEM_VIEW_DATA_H
#define AVION_CORE_RENDER_SUBSYSTEM_VIEW_DATA_H 1

#include <glm/glm.hpp>

namespace avion::core::rendersubsystem::detail
{
  struct ViewData
  {
    glm::mat4 view_matrix{};
    glm::vec3 camera_position{};
  };

} // namespace avion::core::rendersystem

#endif