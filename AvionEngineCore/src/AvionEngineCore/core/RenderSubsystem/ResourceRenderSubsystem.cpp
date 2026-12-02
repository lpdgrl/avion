#include "AvionEngineCore/core/RenderSubsystem/ResourceRenderSubsystem.hpp"

#include "AvionEngineCore/api/backend/backend.hpp"

#include "AvionEngineCore/core/ModelManager/ModelManager.hpp"
#include "AvionEngineCore/core/ModelManager/ModelData.hpp"
#include "AvionEngineCore/core/ModelManager/PrimitiveModel.hpp"

#include "AvionEngineCore/core/TextureManager/TextureManager.hpp"
#include "AvionEngineCore/core/material.hpp"

#include "AvionEngineCore/core/ResourceManager/AssetSystem.hpp"


namespace avion::core::rendersubsystem
{
  ResourceRenderSubsystem::ResourceRenderSubsystem(const resman::AssetSystem& asset_system)
  : m_asset_system(asset_system)
  {

  }

  auto ResourceRenderSubsystem::PrepareResource(std::string_view name_resource, 
    api::backend::Backend& backend, 
    mdm::ModelManager& mm, 
    txm::TextureManager& tm) -> std::uint64_t
  {
    if (auto exist_path = m_asset_system.GetPathByFile(name_resource); exist_path.has_value())
    {
      auto path_resource = exist_path.value();
      auto parent_dir = path_resource.parent_path();
      auto cpu_data = LoadCpuModelData(path_resource.c_str(), mm);
      for (auto& texture : cpu_data.texture_source)
      {
        texture.path = parent_dir / texture.path;
      }
      return CreateResource(name_resource, cpu_data, backend, tm, mm);
    }
    std::unreachable();
  }

  auto ResourceRenderSubsystem::PrepareResource(std::string_view name_resource, bcknd::Backend& backend, 
    mdm::ModelManager& mm, txm::TextureManager& tm, mdm::detail::PrimitiveType type, 
    std::optional<std::vector<mdm::detail::TextureSource>> textures) -> std::uint64_t
  {
    modelmanager::detail::CpuModelData cpu_model_data(std::move(mdm::detail::PrimitiveModel::Make(type)));
    if (textures.has_value())
    {
      cpu_model_data.texture_source = std::move(*textures);
    }
    
    return CreateResource(name_resource, cpu_model_data, backend, tm, mm);
  }

  auto ResourceRenderSubsystem::CreateResource(std::string_view name, mdm::detail::CpuModelData& cpu_data, bcknd::Backend& backend, 
    txm::TextureManager& tm, mdm::ModelManager& mm) -> std::uint64_t
  {
    const detail::GpuResource gpu_resource = backend.CreateModel(cpu_data).id;

    material::Material material;
    if (cpu_data.texture_source.empty()) 
    { 
      material.type = material::MaterialType::kRegular;
      material.shininess = 32.f; 
    }
    else { material = std::move(LoadTextures(cpu_data.texture_source, tm, backend)); }

    const std::uint64_t model_id = mm.CreateModel(name, cpu_data, material);
    m_gpu_resource_storage.try_emplace(model_id, gpu_resource);

    return model_id;
  }

  auto ResourceRenderSubsystem::LoadCpuModelData(std::string_view path_to_model, modelmanager::ModelManager& mm) -> modelmanager::detail::CpuModelData
  {
    modelmanager::detail::CpuModelData model_data;
    
    if (auto result = mm.Load(path_to_model))
    {
      model_data = std::move(result.value());
    }
    return model_data;
  }

  auto ResourceRenderSubsystem::LoadTexture(const mdm::detail::TextureSource& texture_src, 
    material::Material& material, bcknd::Backend& backend, txm::TextureManager& tm) -> void
  {
    if (auto result = tm.LoadTexture(texture_src.path); result.has_value())
    { 
      const auto texture_raw_data = result.value();
      auto [_, gpu_resource] = backend.CreateTexture2D(texture_raw_data);
      switch (texture_src.type)
      {
        case txm::detail::TextureType::kDiffuse:
        {
          material.diffuse_texture.emplace_back(texture_src.type, gpu_resource);
          break;
        }
        case txm::detail::TextureType::kSpecular:
        {
          material.specular_texture.emplace_back(texture_src.type, gpu_resource);
          break;
        }
      }
    }
  }

  auto ResourceRenderSubsystem::LoadTextures(const std::vector<mdm::detail::TextureSource>& textures, 
    txm::TextureManager& tm, api::backend::Backend& backend) -> material::Material
  {
    using namespace material;
    Material material;

    material.shininess = 32.f;
    material.type = (textures.empty()) ? material::MaterialType::kRegular : material::MaterialType::kTexture;

    for (const auto& texture : textures)
    {
      LoadTexture(texture, material, backend, tm);
    }
    return material;
  }
  
  auto ResourceRenderSubsystem::Contains(detail::ModelId model_id) const noexcept -> bool
  {
    if (m_gpu_resource_storage.find(model_id) == m_gpu_resource_storage.cend())
    {
      return false;
    }
    return true;
  }

  auto ResourceRenderSubsystem::Get(detail::ModelId model_id) const noexcept -> detail::GpuResource
  {
    detail::GpuResource gpu_resource = m_gpu_resource_storage.at(model_id);
    return gpu_resource;
  }

  auto ResourceRenderSubsystem::Remove(detail::ModelId model_id) -> bool
  {
    if (Contains(model_id))
    {
      m_gpu_resource_storage.erase(model_id);
      // TODO: Also need delete from GPU!!!
      return true;
    }
    return false;
  }
  
} // namespace avion::core::rendersystem