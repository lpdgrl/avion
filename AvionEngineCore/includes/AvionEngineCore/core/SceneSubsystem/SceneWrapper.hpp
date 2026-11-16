#ifndef AVION_CORE_SUB_SYSTEM_SCENE_WRAPPER_H
#define AVION_CORE_SUB_SYSTEM_SCENE_WRAPPER_H 1

#include <vector>
#include <optional>

#include <AvionEngineCore/core/SceneSubsystem/Attribute.hpp>
#include <AvionEngineCore/core/SceneSubsystem/Entity.hpp>
#include <AvionEngineCore/core/LightSubsystem/Light.hpp>

// forward declaration
namespace avion::core
{
  class Scene;
} 

namespace avion::core::scene
{
  struct SceneWrapper
  {
    SceneWrapper(Scene& scene);

    SceneWrapper(const Scene& other) = delete;
    SceneWrapper(Scene&& other) = delete;

    Scene& operator=(const Scene& rhs) = delete;
    Scene& operator=(Scene&& rhs) = delete;

    ~SceneWrapper() = default;
    
    auto AddAttributeToEntity(EntityID id, Attribute attribute) -> bool;
    auto RemoveAttributeFromEntity(EntityID id, Attribute attribute) -> bool;

    auto GetEntity(EntityID id) noexcept -> std::optional<Entity&>;

    template <typename Tp>
    auto GetAttribute(EntityID id, Attribute attribute) noexcept;

    auto GetEntities() noexcept -> std::vector<Entity>&;

    private:
      Scene& m_scene;
  };

  template <typename Tp>
  auto SceneWrapper::GetAttribute(EntityID id, Attribute attribute) noexcept 
  {
    switch (attribute)
    {
      case Attribute::DirectionalLight:
      {
        return m_scene.template GetAttribute<light::DirectionalLight>(id);
      }
      case Attribute::PointLight:
      {
        return m_scene.template GetAttribute<light::PointLight>(id);
      }
      case Attribute::SpotLight:
      {
        return m_scene.template GetAttribute<light::SpotLight>(id);
      }
      case Attribute::Camera:
      {
        std::unreachable();
      }
    }
  }

} // namespace avion::core::scene

#endif