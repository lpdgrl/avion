#ifndef AVION_CORE_RENDER_SUBSYSTEM_DRAW_DATA_H
#define AVION_CORE_RENDER_SUBSYSTEM_DRAW_DATA_H 1

#include "AvionEngineCore/renderer/transform.hpp"
#include "AvionEngineCore/core/RenderSubsystem/FrameData/GeometryData.hpp"
#include "AvionEngineCore/core/RenderSubsystem/FrameData/MaterialData.hpp"
#include "AvionEngineCore/core/RenderSubsystem/FrameData/AnimationData.hpp"

namespace avion::core::rendersubsystem::detail
{
  struct DrawData
  {
    gfx::Transform transform;
    detail::GeometryData geometry_data;
    detail::MaterialData material_data;
    detail::AnimationData animation_data;
  };

} // namespace avion::core::rendersubsystem

#endif
