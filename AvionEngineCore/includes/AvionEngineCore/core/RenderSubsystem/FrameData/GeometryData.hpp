#ifndef AVION_CORE_RENDER_SUBSYSTEM_GEOMETRY_DATA_H
#define AVION_CORE_RENDER_SUBSYSTEM_GEOMETRY_DATA_H 1

#include <span>
#include "AvionEngineCore/core/ModelManager/ModelData.hpp"

namespace avion::core::rendersubsystem::detail
{
  struct GeometryData
  {
    std::uint64_t gpu_resource{};
    std::span<modelmanager::detail::MeshRange> mesh_range;
  };

} // namespace avion::core::rendersubsystem::detail

#endif
