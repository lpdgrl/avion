#include <gtest/gtest.h>

#include <filesystem>

#include "AvionEngineCore/core/ResourceManager/AssetSystem.hpp"

namespace fs = std::filesystem;

TEST(AssetSystem, Constructor)
{
  using namespace avion::core::resman;
  const fs::path root = fs::temp_directory_path() / "assets";
  fs::create_directory(root);

  EXPECT_THROW(AssetSystem asset_system{""}, std::invalid_argument);
  EXPECT_NO_THROW(AssetSystem asset_system{root});
  EXPECT_THROW(AssetSystem{root / "tree.obj"}, std::invalid_argument);
}

TEST(AssetSystem, IndexFiles)
{
  using namespace avion::core::resman;
  const fs::path root = fs::temp_directory_path() / "assets";
  fs::create_directory(root);

  AssetSystem asset_system{root};
  EXPECT_TRUE(asset_system.IsEmptyFileIndex());

  fs::create_directory(root / "models");
  asset_system.IndexFiles("models/");
  EXPECT_TRUE(asset_system.IsEmptyFileIndex());
}