#include "AvionEngineCore/core/RenderSubsystem/ResourceRenderSubsystem.hpp"

#include "AvionEngineCore/api/backend/backend.hpp"

#include "AvionEngineCore/core/ModelManager/ModelManager.hpp"
#include "AvionEngineCore/core/ModelManager/ModelData.hpp"
#include "AvionEngineCore/core/ModelManager/PrimitiveModel.hpp"

#include "AvionEngineCore/core/TextureManager/TextureManager.hpp"
#include "AvionEngineCore/core/material.hpp"

#include "AvionEngineCore/core/resource_manager.hpp"


namespace avion::core::rendersubsystem
{
  auto ResourceRenderSubsystem::PrepareResource(std::string_view name_resource, std::string_view path_to_resource, 
    api::backend::Backend& backend, 
    mdm::ModelManager& mm, 
    txm::TextureManager& tm) -> std::uint64_t
  {
    auto cpu_model_data = LoadCpuModelData(path_to_resource, mm);
    const detail::GpuResource gpu_resource = backend.CreateModel(cpu_model_data).id;
    auto material = LoadModelTextures(path_to_resource, cpu_model_data.texture_source, tm, backend);
    const auto model_id = mm.CreateModel(name_resource, cpu_model_data, material);

    m_gpu_resource_storage.try_emplace(model_id, gpu_resource);
    return model_id;
  }

  auto ResourceRenderSubsystem::PrepareResource(std::string_view name, bcknd::Backend& backend, mdm::ModelManager& mm, mdm::detail::PrimitiveType type) -> std::uint64_t
  {
    using PrimitiveType = mdm::detail::PrimitiveType;
    modelmanager::detail::CpuModelData cpu_model_data(std::move(mdm::detail::PrimitiveModel::Make(type)));

    const detail::GpuResource gpu_resource = backend.CreateModel(cpu_model_data).id;
    material::Material material;
    material.shininess = 32.f;
    
    const auto model_id = mm.CreateModel(name, cpu_model_data, material);
    m_gpu_resource_storage.try_emplace(model_id, gpu_resource);
    return model_id;
  }

  auto ResourceRenderSubsystem::PrepareResource(std::string_view name, bcknd::Backend& backend, mdm::ModelManager& mm, txm::TextureManager& tm, 
    mdm::detail::PrimitiveType type, const std::vector<mdm::detail::TextureSource>& raw_texture) -> std::uint64_t
  {
    using PrimitiveType = mdm::detail::PrimitiveType;
    modelmanager::detail::CpuModelData cpu_model_data(std::move(mdm::detail::PrimitiveModel::Make(type)));

    const detail::GpuResource gpu_resource = backend.CreateModel(cpu_model_data).id;
    material::Material material = LoadModelTextures(raw_texture, tm, backend);
    
    const auto model_id = mm.CreateModel(name, cpu_model_data, material);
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

  auto ResourceRenderSubsystem::LoadModelTextures(const std::vector<mdm::detail::TextureSource>& textures, 
    txm::TextureManager& tm, api::backend::Backend& backend) -> material::Material
  {
    material::Material material;
    material.shininess = 32.f;
    material.type = (textures.empty()) ? material::MaterialType::kRegular : material::MaterialType::kTexture;

    for (const auto& texture : textures)
    {
      if (auto result = tm.LoadTexture(texture.path); result.has_value())
      { 
        const auto texture_raw_data = result.value();
        auto [_, gpu_resource] = backend.CreateTexture2D(texture_raw_data);
        switch (texture.type)
        {
          case txm::detail::TextureType::kDiffuse:
          {
            material.diffuse_texture.emplace_back(texture.type, gpu_resource);
            break;
          }
          case txm::detail::TextureType::kSpecular:
          {
            material.specular_texture.emplace_back(texture.type, gpu_resource);
            break;
          }
        }
      }
    }
    return material;
  }
  
  auto ResourceRenderSubsystem::LoadModelTextures(std::string_view parent_path, 
    std::vector<mdm::detail::TextureSource>& textures, 
    txm::TextureManager& tm, 
    api::backend::Backend& backend) -> material::Material
  {
    using namespace material;
    // TODO:
    auto path_parent = resman::ResourceManager::FsPath(parent_path).parent_path();

    Material material;
    material.shininess = 32.f;
    material.type = (textures.empty()) ? MaterialType::kRegular : MaterialType::kTexture;

    for (const auto& texture : textures)
    {
      if (auto result = tm.LoadTexture(path_parent / texture.path))
      { 
        const auto texture_raw_data = result.value();
        auto [_, gpu_resource] = backend.CreateTexture2D(texture_raw_data);
        switch (texture.type)
        {
          case txm::detail::TextureType::kDiffuse:
          {
            material.diffuse_texture.emplace_back(texture.type, gpu_resource);
            break;
          }
          case txm::detail::TextureType::kSpecular:
          {
            material.specular_texture.emplace_back(texture.type, gpu_resource);
            break;
          }
        }
      }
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