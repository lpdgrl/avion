#include "AvionEngineCore/core/ModelManager/ModelManager.hpp"
#include "AvionEngineCore/core/Assimp/AssimpModelLoader.hpp"

#include "AvionEngineCore/macro.h"

namespace avion::core::modelmanager
{
  auto ModelManager::Load(std::string_view name) -> std::optional<CpuModelData>
  {
    auto assimp_result = assimp::AssimpModelLoader::Load(name.data());
    if (!assimp_result.has_value())
    {
      std::string msg(name);
      AV_LOG_ERROR("ModelManager::Load: Model by path \"" + msg + "\" isn't exists!");
      return std::nullopt;
    }
    return assimp_result;
  }

  auto ModelManager::CreateModel(std::string_view filename, 
    CpuModelData& cpu_model_data, 
    Material& material) -> ModelId
  {
    const auto id = m_mi_counter.GetValueAfterIncrease();

    m_models.try_emplace(id, filename, cpu_model_data, material, cpu_model_data.has_animation);
    m_models_names.try_emplace(filename.data(), id);

    return id;
  }

  auto ModelManager::GetModelID(std::string_view name) const noexcept -> std::optional<ModelId>
  {
    if (auto it = m_models_names.find(name); it != m_models_names.cend())
    {
      return {it->second};
    }
    return std::nullopt;
  }

  auto ModelManager::Contains(std::string_view name) const noexcept -> bool
  {
    return m_models_names.contains(name);
  }

} // namespace avion::core::modelmanager
