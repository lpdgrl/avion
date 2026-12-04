#include "AvionEngineCore/core/SceneSubsystem/SceneWrapper.hpp"
#include "AvionEngineCore/core/scene.hpp"
#include "AvionEngineCore/core/engine.hpp"

namespace avion::core::scene
{

  auto SceneWrapper::AddEntityToScene(core::engine::Engine& engine, std::string_view name) -> std::uint64_t
  {
    return engine.AddEntityToScene(name);
  }

  auto SceneWrapper::AddEntityToScene(core::engine::Engine& engine, std::string_view name, 
      const std::vector<modelmanager::detail::TextureSource>& raw_texture) -> std::uint64_t
  {
    return engine.AddEntityToScene(name, raw_texture);
  }

  auto SceneWrapper::RemoveEntityFromScene(core::engine::Engine& engine, std::uint64_t id) -> bool
  {
    return engine.RemoveEntityFromScene(id);
  }

  SceneWrapper::SceneWrapper(Scene& scene) : m_scene(scene) {}

  auto SceneWrapper::AddAttributeToEntity(EntityID id, Attribute attribute) -> bool
  {
    return m_scene.AddAttribute(id, attribute);
  }

  auto SceneWrapper::RemoveAttributeFromEntity(EntityID id, Attribute attribute) -> bool
  {
    return m_scene.RemoveAttribute(id, attribute);
  }

  auto SceneWrapper::GetEntity(EntityID id) noexcept -> std::optional<Entity&>
  {
    auto result = m_scene.GetEntity(id);
    return result;
  }
  


} // namespace avion::core::scene
