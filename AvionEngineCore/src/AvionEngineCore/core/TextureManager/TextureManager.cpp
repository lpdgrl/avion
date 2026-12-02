#include "AvionEngineCore/core/TextureManager/TextureManager.hpp"
#include "AvionEngineCore/macro.h"

namespace avion::core::texturemanager
{

  auto TextureManager::LoadTexture(const fs::path& path) -> std::optional<TextureData>
  {
    using namespace std::literals;
    std::optional<TextureData> result;
    if (auto it_texture = m_texture_map.find(path.string()); it_texture != m_texture_map.cend())
    {
      AV_LOG_ERROR(std::format("TextureManager::LoadTexture: The Texture {} is already stored!", path.filename()));
      result;
    }

    auto [it_texture, inserted]  = m_texture_map.try_emplace(path.filename().string(), path.string());
    Texture& texture = it_texture->second;
    if (!texture.LoadTexture())
    { 
      return std::nullopt;
    }
    
    TextureData data
    {
      .color_channels = texture.GetColorChannels(),
      .width = texture.GetWidth(),
      .height = texture.GetHeight(),
      .buffer_size = texture.GetSize(),
      .buffer = texture.GetBuffer()
    };

    result = std::move(data);
    return result;
  }

  auto TextureManager::Contains(std::string_view name) const -> bool
  {
    return m_texture_map.contains(name);
  }

  auto TextureManager::GetTextureData(std::string_view name) const -> std::optional<TextureData>
  {
    auto it_texture = m_texture_map.find(name);
    if (it_texture == m_texture_map.end())
    {
      return std::nullopt;
    }
    const auto& texture = it_texture->second;
    std::optional<TextureData> result;
    TextureData texture_data 
    {
      .color_channels = texture.GetColorChannels(),
      .width = texture.GetWidth(),
      .height = texture.GetHeight(),
      .buffer_size = texture.GetSize(),
      .buffer = texture.GetBuffer()
    };
    result = std::move(texture_data);
    return result;
  }
} // namespace avion::core::texturemanager