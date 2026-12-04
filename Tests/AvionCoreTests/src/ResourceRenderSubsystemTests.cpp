#include <gtest/gtest.h>

#include <string_view>

#include "AvionEngineCore/api/backend/backend.hpp"
#include "AvionEngineCore/core/RenderSubsystem/ResourceRenderSubsystem.hpp"
#include "AvionEngineCore/core/ResourceManager/AssetSystem.hpp"
#include "AvionEngineCore/core/TextureManager/TextureManager.hpp"
#include "AvionEngineCore/core/ModelManager/ModelManager.hpp"

#include <GLFW/glfw3.h>

namespace
{
  class ResourceRenderSubsystemTest : public ::testing::Test
  {
  protected:
    void SetUp() override
    {
#ifdef __linux__
      glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_NULL);
#endif
      ASSERT_TRUE(glfwInit());
#ifdef __linux__
      glfwWindowHint(GLFW_CONTEXT_CREATION_API, GLFW_EGL_CONTEXT_API);
#endif
      glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
      auto* window = glfwCreateWindow(1, 1, "Texture cache test", nullptr, nullptr);
      ASSERT_NE(window, nullptr);
      glfwMakeContextCurrent(window);
      ASSERT_TRUE(gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)));
    }

    void TearDown() override
    {
      if (original_upload)
      {
        glTexImage2D = original_upload;
        original_upload = nullptr;
      }
      glfwTerminate();
#ifdef __linux__
      glfwInitHint(GLFW_PLATFORM, GLFW_ANY_PLATFORM);
#endif
    }

    static void CountTextureUploads()
    {
      upload_count = 0;
      original_upload = glTexImage2D;
      glTexImage2D = [](GLenum target, GLint level, GLint internal_format, GLsizei width, GLsizei height,
                        GLint border, GLenum format, GLenum type, const void* pixels)
      {
        ++upload_count;
        original_upload(target, level, internal_format, width, height, border, format, type, pixels);
      };
    }

    static inline PFNGLTEXIMAGE2DPROC original_upload{};
    static inline unsigned int upload_count{};
  };

  TEST_F(ResourceRenderSubsystemTest, TwoMaterialsReuseOneTextureUpload)
  {
    using namespace avion::core;
    using avion::api::backend::Backend;
    using modelmanager::detail::TextureSource;

    const std::filesystem::path assets_dir{AVION_TEST_ASSETS_DIR};
    ASSERT_TRUE(std::filesystem::is_directory(assets_dir));
    resman::AssetSystem assets(assets_dir);
    resman::ResourceManager resources(assets_dir.parent_path().string());
    resources.RegisterResource(resman::ResourceType::kFont, "fonts");
    resources.RegisterResource(resman::ResourceType::kShader, "shaders");
    RenderStatistics statistics{};
    Backend backend(Backend::RenderAPI::kOpengl, resources, statistics);
    backend.Init({});

    rendersubsystem::ResourceRenderSubsystem subsystem(assets);
    texturemanager::TextureManager textures;
    const std::vector<TextureSource> sources{
      {TextureSource::TextureType::kDiffuse, assets.Resolve("models/backpack/backpack_diffuse.jpg")}
    };

    CountTextureUploads();
    const auto first = subsystem.LoadTextures(sources, textures, backend);
    ASSERT_EQ(first.diffuse_texture.size(), 1u);
    ASSERT_NE(first.diffuse_texture.front().id, 0u);
    EXPECT_EQ(upload_count, 1u);

    // A fresh CPU cache makes an unnecessary second file load observable.
    const auto filename = sources.front().path.filename().string();
    ASSERT_TRUE(textures.Contains(filename));
    texturemanager::TextureManager second_cpu_cache;
    const auto second = subsystem.LoadTextures(sources, second_cpu_cache, backend);
    ASSERT_EQ(second.diffuse_texture.size(), 1u);
    EXPECT_EQ(second.diffuse_texture.front().id, first.diffuse_texture.front().id);
    EXPECT_FALSE(second_cpu_cache.Contains(filename));
    EXPECT_EQ(upload_count, 1u);
  }

  TEST_F(ResourceRenderSubsystemTest, NonExistentFile)
  {
    using namespace avion::core;
    using avion::api::backend::Backend;
    using modelmanager::detail::TextureSource;
    using namespace std::literals;

    const std::filesystem::path assets_dir{AVION_TEST_ASSETS_DIR};
    ASSERT_TRUE(std::filesystem::is_directory(assets_dir));
    resman::AssetSystem assets(assets_dir);

    resman::ResourceManager resources(assets_dir.parent_path().string());
    resources.RegisterResource(resman::ResourceType::kFont, "fonts");
    resources.RegisterResource(resman::ResourceType::kShader, "shaders");

    RenderStatistics statistics{};
    Backend backend(Backend::RenderAPI::kOpengl, resources, statistics);
    backend.Init({});

    std::string_view dummy_resource("models/dummy.obj"sv);
    rendersubsystem::ResourceRenderSubsystem subsystem(assets);
    texturemanager::TextureManager textures;
    modelmanager::ModelManager mm;
    
    auto model_id = subsystem.PrepareResource(dummy_resource, backend, mm, textures);
    EXPECT_EQ(model_id, 0u);
  }
}
