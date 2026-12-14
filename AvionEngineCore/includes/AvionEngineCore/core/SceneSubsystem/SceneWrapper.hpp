#ifndef AVION_CORE_SUB_SYSTEM_SCENE_WRAPPER_H
#define AVION_CORE_SUB_SYSTEM_SCENE_WRAPPER_H 1

#include <vector>
#include <optional>
#include <string_view>
#include <cstdint>

#include <AvionEngineCore/core/SceneSubsystem/Attribute.hpp>
#include <AvionEngineCore/core/SceneSubsystem/Entity.hpp>
#include <AvionEngineCore/core/LightSubsystem/Light.hpp> 
#include <AvionEngineCore/core/ModelManager/ModelData.hpp>
#include "AvionEngineCore/core/scene.hpp"

// forward declaration
namespace avion::core
{
  class Scene;
  
  namespace engine
  {
    class Engine;
  }

  namespace modelmanager::detail
  {
    struct TextureSource;
  }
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
    
    AV_ATTR_NODISCARD auto AddEntityToScene(core::engine::Engine& engine, std::string_view) -> std::uint64_t;
    AV_ATTR_NODISCARD auto AddEntityToScene(core::engine::Engine& engine, std::string_view name, 
      const std::vector<modelmanager::detail::TextureSource>& raw_texture) -> std::uint64_t;
    AV_ATTR_NODISCARD auto RemoveEntityFromScene(core::engine::Engine& engine, std::uint64_t id) -> bool;
    AV_ATTR_NODISCARD auto AddAttributeToEntity(EntityID id, Attribute attribute) -> bool;
    AV_ATTR_NODISCARD auto RemoveAttributeFromEntity(EntityID id, Attribute attribute) -> bool;

    auto GetEntity(EntityID id) noexcept -> std::optional<Entity&>;

    template <typename Tp>
    auto GetAttribute(EntityID id) noexcept;

    private:
      Scene& m_scene;
  };

  template <typename Tp>
  auto SceneWrapper::GetAttribute(EntityID id) noexcept 
  {
    return m_scene.template GetAttribute<Tp>(id);
  }

} // namespace avion::core::scene

#endif