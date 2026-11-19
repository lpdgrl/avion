#ifndef AVION_CORE_RENDER_SUBSYSTEM_DECORATOR_H
#define AVION_CORE_RENDER_SUBSYSTEM_DECORATOR_H 1

#include "AvionEngineCore/core/RenderSubsystem/ResourceRenderSubsystem.hpp"
#include "AvionEngineCore/core/SceneSubsystem/SceneItemRenderable.hpp"

#include "AvionEngineCore/macro.h"

// forward declaration
namespace avion::core
{ 
  namespace modelmanager
  {
    namespace detail
    {
      struct CpuModelData;
      struct TextureSource;
    }
    class ModelManager;
  }
  namespace texturemanager
  {
    class TextureManager;
  }
  namespace material
  {
    struct Material;
  }
}

// forward declaration
namespace avion::api::backend
{
  class Backend;
}

namespace avion::core::rendersubsystem
{
  auto PrepareItemToDraw(std::vector<scene::SceneItemRenderable> const& scene_items, 
    mdm::ModelManager &mm, txm::TextureManager const& tm, bcknd::Backend &backend, ResourceRenderSubsystem const& rrs) -> void;

} // namespace avion::core::rendersubsystem

#endif