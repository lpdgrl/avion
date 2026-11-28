#ifndef AVION_CORE_TEXTURE_MANAGER_H
#define AVION_CORE_TEXTURE_MANAGER_H 1

#include <unordered_map>
#include <string>
#include <string_view>
#include <optional>
#include <filesystem>

#include "AvionEngineCore/core/texture.hpp"
#include "AvionEngineCore/core/TextureManager/TextureHandler.hpp"

namespace fs = std::filesystem;

namespace avion::core::texturemanager
{
  class TextureManager
  {
    private:
      struct StringHash : std::hash<std::string_view>
      {
        using is_transparent = std::true_type;
      };

    public:
      using FileName = std::string;
      using Texture = core::Texture;
      using TextureData = detail::TextureData;
      using TextureMap = std::unordered_map<FileName, Texture, StringHash, std::equal_to<>>;

      TextureManager() = default;

      TextureManager(const TextureManager& other) = delete;
      TextureManager(TextureManager&& other) = delete;
      
      TextureManager& operator=(const TextureManager& rhs) = delete;
      TextureManager& operator=(TextureManager&& rhs) = delete;

      ~TextureManager() = default;

      auto            LoadTexture(const fs::path& path) -> std::optional<TextureData>;
      auto            Contains(std::string_view name) const -> bool;
      
      template <typename Self>
      decltype(auto) GetTexture(this Self& self, std::string_view name);
      auto           GetTextureData(std::string_view name) const -> std::optional<TextureData>;


    private:
      TextureMap m_texture_map;
  };

  template <typename Self>
  decltype(auto) TextureManager::GetTexture(this Self& self, std::string_view name)
  {
    using ReturnType = std::conditional_t<
      std::is_const_v<std::remove_reference_t<Self>>,
      std::optional<const Texture&>,
      std::optional<Texture&>>;

    ReturnType result; 
    auto it_texture = self.m_texture_map.find(name);
    if (it_texture == std::begin(self.m_texture_map))
    {
      return result;
    }
    result = it_texture->second;
    return result;
  }
} // namespace avion::core::texturemanager

#endif 