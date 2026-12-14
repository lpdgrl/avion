#include "AvionEngineCore/core/ResourceManager/AssetSystem.hpp"
#include "AvionEngineCore/macro.h"

namespace avion::core::resman
{
  AssetSystem::AssetSystem(std::filesystem::path path)
  : m_root(std::move(path))
  {
    if (!fs::is_directory(m_root))
    {
      throw std::invalid_argument("AssetSystem: expected exists resource directory: " 
        + m_root.string());
    }
  }

  auto AssetSystem::IndexFiles(const fs::path& directory) -> void
  {
    for (const auto& entry : fs::recursive_directory_iterator(m_root / directory))
    {
      if (entry.is_regular_file())
      {
        const auto& path = entry.path();
        const auto [_, inserted] = m_index.try_emplace(path.filename().string(), path);
        if (!inserted)
        {
          AV_LOG_ERROR("AssetSystem::IndexFiles: Duplicate file: " + path.string());
        }
        else 
        {
          AV_LOG_INFO("AssetSystem::IndexFiles: Register file: " + path.string());
        }
      }
    }
  }

  auto AssetSystem::Resolve(std::filesystem::path path) const -> std::filesystem::path
  {
    return m_root / path;
  };

  auto AssetSystem::GetPathByFile(std::string_view name) const -> std::optional<fs::path>
  {
    std::optional<fs::path> result;

    const auto it = m_index.find(name);
    if (it == m_index.cend())
    {
      return result;
    }
    result = it->second;
    return result;
  }

  auto AssetSystem::IsEmptyFileIndex() const -> bool
  {
    return m_index.empty();
  }
} // namespace avion::core::resman