#ifndef AVION_CORE_RENDER_SUBSYSTEM_FRAME_H
#define AVION_CORE_RENDER_SUBSYSTEM_FRAME_H 1

#include <vector>

#include "AvionEngineCore/core/RenderSubsystem/FrameData/DrawData.hpp"
#include "AvionEngineCore/core/RenderSubsystem/FrameData/LightData.hpp"
#include "AvionEngineCore/core/RenderSubsystem/FrameData/ViewData.hpp"

namespace avion::core::rendersubsystem
{
  struct Frame
  {
    std::vector<detail::DrawData> draw_data;
    detail::LightData light_data;
    detail::ViewData view_data;
  };

} // namespace avion::core::rendersubsystem

#endif
