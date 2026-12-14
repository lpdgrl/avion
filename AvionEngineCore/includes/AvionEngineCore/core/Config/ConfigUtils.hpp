#ifndef AVION_CORE_CONFIG_UTILS_H
#define AVION_CORE_CONFIG_UTILS_H 1

#include <filesystem>

#include "AvionEngineCore/core/Config/EngineConfig.hpp"

namespace avion::core::config
{
  auto ReadConfig(std::filesystem::path const& path) -> EngineConfig;
  
} // namespace avion::core::config

#endif
