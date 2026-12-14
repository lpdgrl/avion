#include <gtest/gtest.h>

#include <stdexcept>

#include "AvionEngineCore/core/Config/ConfigUtils.hpp"

namespace
{
  namespace fs = std::filesystem;
  namespace avc = avion::core;

  using avc::config::EngineConfig;
  using avc::config::ReadConfig;
  
  TEST(ReadConfig, NonExistPath)
  {
    const fs::path project_dir(AVION_TEST_ASSETS_DIR);
    const fs::path path{"engine.cfg"};
    EXPECT_THROW(ReadConfig(path), std::runtime_error);
    EXPECT_NO_THROW(ReadConfig(project_dir / "config/engine.cfg"));

  }
}
