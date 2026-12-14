#ifndef AVION_CORE_ENGINE_CONFIG_H
#define AVION_CORE_ENGINE_CONFIG_H 1

#include <string>
#include <filesystem>
#include <unordered_map>
#include <cstdint>

namespace avion::core::config
{

  struct EngineConfig
  {
    std::string window_title{"Avion"};
    std::size_t window_width{1920};
    std::size_t window_height{1080};

    std::filesystem::path resources_root{"assets/"};

    std::unordered_map<std::string, std::string> shaders;
  }; 

} // namespace avion::core::config

#endif