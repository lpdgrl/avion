#ifndef AVION_CORE_RESMAN_ASSET_SYSTEM_H
#define AVION_CORE_RESMAN_ASSET_SYSTEM_H 1

#include <filesystem>
#include <unordered_map>
#include <string>
#include <optional>
#include <string_view>

namespace avion::core::resman
{
  namespace fs = std::filesystem;
  class AssetSystem
  {
    private:
      struct StringHash : public std::hash<std::string_view>
      {
        using is_transparent = void;
      };
      
    public:
      using FileIndex = std::unordered_map<std::string, fs::path, StringHash, std::equal_to<>>;
      
      AssetSystem(fs::path path);
      auto IndexFiles(const fs::path& directory) -> void;
      auto Resolve(fs::path path) const -> fs::path;

      auto GetPathByFile(std::string_view name) const -> std::optional<fs::path>;

      auto IsEmptyFileIndex() const -> bool;
  private:
    FileIndex m_index;
    fs::path m_root;
  };

} // namespace avion::core::resman

#endif