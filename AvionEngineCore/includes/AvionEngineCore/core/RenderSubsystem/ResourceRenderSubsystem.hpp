#ifndef AVION_CORE_RENDER_SUBSYSTEM_RESOURCE_H
#define AVION_CORE_RENDER_SUBSYSTEM_RESOURCE_H 1

#include <unordered_map>
#include <cstdint>
#include <string_view>
#include <string>
#include <vector>
#include <filesystem>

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
      enum class PrimitiveType : uint8_t;
    }
    class ModelManager;
  }

  namespace texturemanager
  {
    class TextureManager;

    namespace detail
    {
      enum class TextureType;
    }
  }

  namespace material
  {
    struct Material;
  }

  namespace resman
  {
    class AssetSystem;
  }
}

// forward declaration
namespace avion::api::backend
{
  class Backend;
}

namespace avion::core::rendersubsystem
{
  namespace detail
  {
    using GpuResource = std::uint64_t;
    using ModelId     = std::uint64_t;
  } // namespace avion::core::rendersubsystem::detail

  namespace mdm = modelmanager;
  namespace txm = texturemanager;
  namespace bcknd = api::backend;
  namespace fs = std::filesystem;

  class ResourceRenderSubsystem
  {
    public:
      ResourceRenderSubsystem(const resman::AssetSystem& asset_system);

      ResourceRenderSubsystem(const ResourceRenderSubsystem& other) = delete;
      ResourceRenderSubsystem(ResourceRenderSubsystem&& other) = delete;
      ResourceRenderSubsystem& operator=(const ResourceRenderSubsystem& rhs) = delete;
      ResourceRenderSubsystem& operator=(ResourceRenderSubsystem&& rhs) = delete;

      ~ResourceRenderSubsystem() = default;

      AV_ATTR_NODISCARD auto PrepareResource(std::string_view name_resource, 
        api::backend::Backend& backend, mdm::ModelManager& mm, txm::TextureManager& tm) -> std::uint64_t;

      AV_ATTR_NODISCARD auto PrepareResource(std::string_view name, bcknd::Backend& backend, 
        mdm::ModelManager& mm, txm::TextureManager& tm, mdm::detail::PrimitiveType type, 
        std::optional<std::vector<mdm::detail::TextureSource>> textures = {}) -> std::uint64_t;

      AV_ATTR_NODISCARD auto LoadTextures(const std::vector<mdm::detail::TextureSource>& textures, 
        txm::TextureManager& tm, bcknd::Backend& backend) -> material::Material;

      AV_ATTR_NODISCARD auto Get(detail::ModelId model_id) const noexcept -> detail::GpuResource;
      AV_ATTR_NODISCARD auto Contains(detail::ModelId model_id) const noexcept -> bool;
      // Delete gpu resource!!
      AV_ATTR_NODISCARD auto Remove(detail::ModelId model_id) -> bool;

    private:
      AV_ATTR_NODISCARD auto CreateResource(std::string_view name, mdm::detail::CpuModelData& cpu_data, bcknd::Backend& backend, 
        txm::TextureManager& tm, mdm::ModelManager& mm) -> std::uint64_t;

      AV_ATTR_NODISCARD auto LoadCpuModelData(std::string_view path_to_model, mdm::ModelManager& mm) -> mdm::detail::CpuModelData;

      auto LoadTexture(const fs::path& path, bcknd::Backend& backend, txm::TextureManager& tm) -> std::optional<detail::GpuResource>;
      auto AttachTexture(material::Material& material, txm::detail::TextureType type, detail::GpuResource resource) const noexcept -> void; 

    private:
      const resman::AssetSystem& m_asset_system;
      std::unordered_map<std::uint64_t, detail::GpuResource> m_gpu_resource_storage;
      std::unordered_map<std::string, detail::GpuResource> m_texture_resources;
  };

} // namespace avion::core::rendersystem

#endif