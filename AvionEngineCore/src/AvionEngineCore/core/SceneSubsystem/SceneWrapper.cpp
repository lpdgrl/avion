#include "AvionEngineCore/core/SceneSubsystem/SceneWrapper.hpp"
#include "AvionEngineCore/core/scene.hpp"

namespace avion::core::scene
{
  SceneWrapper::SceneWrapper(Scene& scene) : m_scene(scene) {}

  auto SceneWrapper::AddAttributeToEntity(EntityID id, Attribute attribute) -> bool
  {
    return m_scene.AddAttribute(id, attribute);
  }

  auto SceneWrapper::RemoveAttributeFromEntity(EntityID id, Attribute attribute) -> bool
  {
    return false;
  }

  auto SceneWrapper::GetEntity(EntityID id) -> Entity&
  {

  }

  auto SceneWrapper::GetEntities() -> void
  {

  }


} // namespace avion::core::scene
