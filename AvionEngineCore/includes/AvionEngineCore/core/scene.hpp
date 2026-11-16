#pragma once

#include <vector>
#include <unordered_map>
#include <algorithm>
#include <type_traits>
#include <deque>
#include <ranges>
#include <optional>
#include <cstdint>
#include <variant>
#include <functional>

#include "AvionEngineCore/core/object.hpp"
#include "AvionEngineCore/core/ISceneItem.hpp"
#include "AvionEngineCore/renderer/camera.hpp"

#include "AvionEngineCore/core/Common/CameraProxy.hpp"
#include "AvionEngineCore/core/Common/MiCounter.hpp"

#include "AvionEngineCore/core/ModelManager/ModelManager.hpp"

#include "AvionEngineCore/core/Serialization/Detail/EntitySerialize.hpp"

#include "AvionEngineCore/core/SceneSubsystem/Attribute.hpp"
#include "AvionEngineCore/core/SceneSubsystem/Entity.hpp"
#include "AvionEngineCore/core/LightSubsystem/Light.hpp"


namespace avion::core::scene::detail
{
  template <typename T>
  constexpr std::string TypeObjectToString(T type)
  { 
    using LightType = core::LightType;
  
    std::string result;
    if constexpr (std::is_same_v<T, LightType>)
    {
      switch(type)
      {
        case LightType::kDirLight:
        {
          result = "DirLight";
          break;
        }
        case LightType::kPointLight:
        {
          result = "PointLight";
          break;
        }
        case LightType::kSpotLight:
        {
          result = "SpotLight";
          break;
        }
        case LightType::kSimpleLight:
        {
          result = "SimpleLight";
          break;
        }
        case LightType::kUnknownLight:
        {
          result = "UnknownLight";
          break;
        }
      }
    }
    return result;
  }

  template <typename F>
  decltype(auto) DispatchAttributeType(F&& callable, scene::Attribute attribute) noexcept
  {
    using namespace core::scene;
    switch (attribute)
    {
      case Attribute::DirectionalLight:
      {
        return std::invoke(std::forward<F>(callable), std::type_identity<light::DirectionalLight>{});
      }
      case Attribute::PointLight:
      {
        return std::invoke(std::forward<F>(callable), std::type_identity<light::PointLight>{});
      }
      case Attribute::SpotLight:
      {
        return std::invoke(std::forward<F>(callable), std::type_identity<light::SpotLight>{});
      }
      case Attribute::Camera:
      {
        std::unreachable();
      }
      default:
      {
        std::unreachable();
      }
    }
  }
} // namespace avion::core::detail

// Forward declaration
namespace avion::core::resman
{
  class ResourceManager;
}

namespace avion::core {
  class Scene {
  public:
    using ModelManager  = modelmanager::ModelManager;
    using TextureManager = texturemanager::TextureManager;
    using SceneItems    = std::deque<std::unique_ptr<ISceneItem>>;
    using CacheItems    = std::unordered_map<std::uint32_t, ISceneItem&>;
    using CacheLightItems = std::vector<LightItem*>;
    using ResManager    = resman::ResourceManager;
    using Camera        = gfx::Camera;
    using CameraData    = gfx::CameraData;
    using CameraProxy   = common::CameraProxy;
    using PrimitiveType = modelmanager::detail::PrimitiveType;
    using EntitySerialize = serialization::detail::EntitySerialize;

    using ModelID            = std::uint64_t;
    using MiCounter          = common::MiCounter<scene::EntityID>;
    using EntityStorage      = std::vector<scene::Entity>;

    template <typename T>
    using EntityAttribMap = std::unordered_map<scene::EntityID, T>;

    template <typename Tp>
    using AttribRef = std::reference_wrapper<Tp>;

    template <typename Self>
    using EntityRef = std::reference_wrapper<std::conditional_t<
      std::is_const_v<std::remove_reference_t<Self>>,
      const scene::Entity,
      scene::Entity>>;
    
    template <typename Self>
    using EntityStorageRef = std::conditional_t<
      std::is_const_v<std::remove_reference_t<Self>>,
      const EntityStorage,
      EntityStorage>;

    using EntityAttribRef = std::variant<std::monostate, 
     std::reference_wrapper<EntityAttribMap<ModelID>>,
     std::reference_wrapper<EntityAttribMap<light::DirectionalLight>>,
     std::reference_wrapper<EntityAttribMap<light::PointLight>>,
     std::reference_wrapper<EntityAttribMap<light::SpotLight>>,
     std::reference_wrapper<EntityAttribMap<gfx::Camera>>>;

  private:
    MiCounter                                m_mi_counter;
    EntityStorage                            m_entities;
    EntityAttribMap<ModelID>                 m_entity_models;
    EntityAttribMap<light::DirectionalLight> m_attrib_directional_lights;
    EntityAttribMap<light::PointLight>       m_attrib_point_lights;
    EntityAttribMap<light::SpotLight>        m_attrib_spot_lights;
    EntityAttribMap<gfx::Camera>             m_attrib_cameras;

    ModelManager& m_model_manager;
    TextureManager& m_texture_manager;
    SceneItems    m_storage_items;
    CacheItems    m_cache_items;
    CacheLightItems m_cache_light_items; 
    Camera        m_camera;
    std::uint32_t m_last_scene_item_id{};
    std::uint32_t m_number_point_light;
    std::uint32_t m_number_spot_light;

  public:
    Scene() = default;
    explicit Scene(size_t number_object, ModelManager& model_manager, TextureManager& texture_manager);

    Scene(const Scene& scene) = delete;
    Scene(Scene&& scene) = delete;

    Scene& operator=(const Scene& scene) = delete;
    Scene& operator=(Scene&& scene) = delete;

    ~Scene();

    AV_ATTR_NODISCARD auto CreateEntity(std::string_view name, ModelID model_id) -> std::uint64_t;
    AV_ATTR_NODISCARD auto RemoveEntity(scene::EntityID id) -> bool;
    AV_ATTR_NODISCARD auto AddAttribute(scene::EntityID id, scene::Attribute attribute) -> bool;
    AV_ATTR_NODISCARD auto RemoveAttribute(scene::EntityID id, scene::Attribute attribute) -> bool;
    
    template <typename Self>
    AV_ATTR_NODISCARD auto GetEntity(this Self&& self, scene::EntityID id) noexcept -> std::optional<EntityRef<Self>>;

    template <typename Self>
    AV_ATTR_NODISCARD auto GetEntities(this Self&& self) noexcept -> EntityStorageRef<Self>&;

    template <typename Tp, typename Self>
    AV_ATTR_NODISCARD 
    decltype(auto)         GetAttribute(this Self& self, scene::EntityID id) noexcept;
    
    AV_ATTR_NODISCARD auto GetModelID(scene::EntityID id) const noexcept -> std::optional<ModelID>;

    AV_ATTR_NODISCARD auto HasAttribute(scene::EntityID id, scene::Attribute attribute) const noexcept -> bool;

    AV_ATTR_NODISCARD auto AddItem(LightType type) -> bool;
    AV_ATTR_NODISCARD auto AddItem(const std::string& name) -> bool;
    AV_ATTR_NODISCARD auto AddItem(PrimitiveType type) -> bool;
    
    auto DeleteScene() noexcept -> void;
    auto DeleteItem(std::uint32_t id) noexcept -> bool;
    
    AV_ATTR_NODISCARD auto Import() noexcept -> bool;
    AV_ATTR_NODISCARD auto Export() const -> bool;

    SceneItems& GetSceneItems();
    const SceneItems&  GetSceneItems() const noexcept;
    std::optional<ISceneItem&> GetItem(std::uint32_t id) noexcept;

    CacheLightItems& GetCacheLightItems() noexcept { return m_cache_light_items; }
    std::uint32_t GetNumberPointLight() const noexcept { return m_number_point_light; }
    std::uint32_t GetNumberSpotLight() const noexcept { return m_number_spot_light; }

    // Camera interact 
    CameraData GetCameraData() const noexcept;
    CameraProxy& GetCameraProxy() noexcept { return m_camera.GetProxy(); }

  private:
    AV_ATTR_NODISCARD auto RemoveAllAttributesEntity(scene::EntityID id) noexcept -> bool;

    AV_ATTR_NODISCARD auto HasAnyAttributes(scene::EntityID id) const noexcept -> bool;

    template <typename Attribute>
    AV_ATTR_NODISCARD
    auto RemoveAttribute(scene::EntityID id) -> bool;

    template <typename Attribute>
    AV_ATTR_NODISCARD
    auto ApplyAttribute(scene::EntityID id) -> bool;

    template <typename ContainerType, typename ComponentMap = std::remove_const_t<const ContainerType>>
    AV_ATTR_NODISCARD
    decltype(auto) FindInComponentMap(scene::EntityID id, ComponentMap& map) const;

    template <typename Tp, typename Self>
    AV_ATTR_NODISCARD
    auto& GetAttribStorage(this Self& self) noexcept;

    // factory member func
    std::unique_ptr<ILight> MakeSourceLight(LightType type) const noexcept; 
    std::uint32_t IncAndGetId() noexcept { return ++m_last_scene_item_id; } 
  };

  template <typename Attribute>
  AV_ATTR_NODISCARD
  auto Scene::RemoveAttribute(scene::EntityID id) -> bool
  {
    auto& storage = GetAttribStorage<Attribute>();
    auto count_erase = storage.erase(id);
    return count_erase > 0 ? true : false;
  }

  template <typename Attribute>
  auto Scene::ApplyAttribute(scene::EntityID id) -> bool
  {
    Attribute attr{};
    auto& storage = GetAttribStorage<Attribute>();
    auto [_, result] = storage.try_emplace(id, std::move(attr));
    return result;
  }

  template <typename ContainerType, typename ComponentMap>
  decltype(auto) Scene::FindInComponentMap(scene::EntityID id, ComponentMap& map) const
  {
    using ReturnType = ComponentMap::mapped_type;
    std::optional<ReturnType> result;
    auto iter = map.find(id);
    if (iter == map.end())
    {
      AV_LOG_DEBUG("Scene::Find(EntityID, ComponentMap&): id = " + std::to_string(id) + " isn't exists!");
      return result;
    }
    result = iter->second;
    return result;
  }

  template <typename Tp, typename Self>
  auto& Scene::GetAttribStorage(this Self& self) noexcept
  {
    if constexpr (std::is_same_v<Tp, light::DirectionalLight>)
    {
      return self.m_attrib_directional_lights;
    }
    else if constexpr (std::is_same_v<Tp, light::PointLight>)
    {
      return self.m_attrib_point_lights;
    }
    else if constexpr (std::is_same_v<Tp, light::SpotLight>)
    {
      return self.m_attrib_spot_lights;
    }
    else if constexpr (std::is_same_v<Tp, gfx::Camera>)
    {
      std::unreachable();
    }
    else
    {
      static_assert(!sizeof(Tp), "GetAttribStorage(): Unsupported attribute type");
    }
  }

  template <typename Tp, typename Self>
  decltype(auto) Scene::GetAttribute(this Self& self, scene::EntityID id) noexcept
  {
    using RawType = std::conditional_t<
      std::is_const_v<std::remove_reference_t<Self>>,
      const Tp,
      Tp
    >;

    using ReturnType = std::optional<AttribRef<RawType>>;
    ReturnType result;

    decltype(auto) storage = self.template GetAttribStorage<Tp>();
    auto it = storage.find(id);
    if (it == std::end(storage))
    {
      return result;
    }

    result = AttribRef<RawType>(it->second);
    return result;
  }

  template <typename Self>
  auto Scene::GetEntity(this Self&& self, scene::EntityID id) noexcept -> std::optional<EntityRef<Self>>
  {
    namespace rng = std::ranges;
    std::optional<EntityRef<Self>> result;
    
    auto it = rng::find_if(self.m_entities, [&id] (const scene::Entity& entity) { return entity.entity_id == id; });
    if (it == std::end(self.m_entities))
    {
      AV_LOG_INFO(std::format("The entity with id = {} isn't exists!", id));
      return result;
    }

    result = *it;
    return result;
  }

  template <typename Self>
  auto Scene::GetEntities(this Self&& self) noexcept -> EntityStorageRef<Self>&
  {
    return self.m_entities;
  }

} // namespace avion::core

