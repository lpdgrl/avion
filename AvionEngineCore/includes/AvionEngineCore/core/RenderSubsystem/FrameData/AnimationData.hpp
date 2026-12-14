#ifndef AVION_CORE_RENDER_SUBSYSTEM_ANIMATION_DATA_H
#define AVION_CORE_RENDER_SUBSYSTEM_ANIMATION_DATA_H 1

#include <vector>
#include <glm/glm.hpp>

namespace avion::core::rendersubsystem::detail
{
  struct AnimationData
  {
    bool has_animation{};
    std::vector<glm::mat4> bones_matrices{};
  };

} // namespace avion::core::rendersubsystem

#endif
