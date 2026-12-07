#ifndef AVION_CORE_RENDER_SUBSYSTEM_DECORATOR_H
#define AVION_CORE_RENDER_SUBSYSTEM_DECORATOR_H 1

#include "AvionEngineCore/core/RenderSubsystem/ResourceRenderSubsystem.hpp"
#include "AvionEngineCore/core/SceneSubsystem/SceneItemRenderable.hpp"

#include "AvionEngineCore/macro.h"

// forward declaration
namespace avion::core
{ 
  class Scene;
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
  auto UpdateAnimation(const float dt, std::vector<scene::SceneItemRenderable> const& items, mdm::ModelManager& mm) -> void;

  auto SubmitDrawData(std::vector<scene::SceneItemRenderable> const& scene_items, 
    mdm::ModelManager &mm, bcknd::Backend &backend, ResourceRenderSubsystem const& rrs) -> void;
  auto SubmitCameraData(core::Scene const& scene, bcknd::Backend &backend) -> void;
  auto SubmitLightData(std::vector<core::scene::LightItem> const& light_items, bcknd::Backend& backend) -> void;
} // namespace avion::core::rendersubsystem

#endif