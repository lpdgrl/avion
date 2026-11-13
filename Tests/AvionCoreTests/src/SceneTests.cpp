#include <gtest/gtest.h>

#include <string_view>

#include "AvionEngineCore/core/scene.hpp"
#include "AvionEngineCore/core/SceneSubsystem/SceneWrapper.hpp"

#include "AvionEngineCore/core/ModelManager/ModelManager.hpp"
#include "AvionEngineCore/core/TextureManager/TextureManager.hpp"

template <typename Tp>
using AttribRefNonConst = std::optional<std::reference_wrapper<Tp>>;

template <typename Tp>
using AttribRefConst = std::optional<std::reference_wrapper<const Tp>>;

// GLOBAL VARIABLE !!!
constexpr std::size_t number_objects{10};
avion::core::modelmanager::ModelManager mm;
avion::core::texturemanager::TextureManager tm;

TEST(Scene, CreateEntity)
{
  using namespace avion::core;

  {
    std::uint64_t model_id{100};
    Scene scene(number_objects, mm, tm);
    auto entity_id = scene.CreateEntity("object1", model_id);
    EXPECT_EQ(entity_id, 1);

    {
      std::uint64_t return_model_id = scene.GetModelID(entity_id).value_or(0);
      EXPECT_EQ(return_model_id, model_id);
    }
    
    AV_ATTR_MAYBE_UNUSED std::uint64_t id{};
    for (std::size_t i = 1; i <= 10; ++i)
    {
      std::string name_object("object");
      name_object.append(std::to_string(i));
      id = scene.CreateEntity(name_object, i);
    }

    std::uint64_t exp_model_id = 10;
    std::uint64_t return_model_id = scene.GetModelID(id).value_or(0);
    EXPECT_EQ(exp_model_id, return_model_id);

    std::uint64_t exp_entity_id = 11;
    EXPECT_EQ(id, exp_entity_id);
  }
}

TEST(Scene, GetModelID)
{
  using namespace avion::core;
  {
    std::uint64_t model_id{100};
    Scene scene(number_objects, mm, tm);
    auto entity_id = scene.CreateEntity("object1", model_id);

    EXPECT_EQ(scene.GetModelID(entity_id).value_or(0), model_id);

    AV_ATTR_MAYBE_UNUSED std::uint64_t id{};
    for (std::size_t i = 1; i <= 10; ++i)
    {
      std::string name_object("object");
      name_object.append(std::to_string(i));
      id = scene.CreateEntity(name_object, i);
      std::uint64_t exp_model_id = scene.GetModelID(id).value_or(0);
      EXPECT_EQ(exp_model_id, i);
    }

    std::uint64_t exp_model_id = 10;
    std::uint64_t return_model_id = scene.GetModelID(id).value_or(0);
    EXPECT_EQ(exp_model_id, return_model_id);
  }
}

TEST(Scene, AddAttributeToEntity)
{
  using namespace avion::core;
  {
    std::uint64_t model_id{100};
    Scene scene(number_objects, mm, tm);
    auto entity_id = scene.CreateEntity("PointLight", model_id);
    auto result = scene.AddAttribute(entity_id, scene::Attribute::PointLight);
    EXPECT_TRUE(result);
    EXPECT_TRUE(scene.HasAttribute(entity_id, scene::Attribute::PointLight));

    EXPECT_FALSE(scene.AddAttribute(entity_id, scene::Attribute::PointLight));
    EXPECT_FALSE(scene.AddAttribute(entity_id, scene::Attribute::DirectionalLight));
  }
}

TEST(Scene, HasAttribute)
{
  using namespace avion::core;
  {
    std::uint64_t model_id{100};
    Scene scene(number_objects, mm, tm);
    auto entity_id = scene.CreateEntity("PointLight", model_id);
    auto result = scene.AddAttribute(entity_id, scene::Attribute::PointLight);
    EXPECT_TRUE(result);
    
    EXPECT_TRUE(scene.HasAttribute(entity_id, scene::Attribute::PointLight));
    EXPECT_FALSE(scene.HasAttribute(entity_id, scene::Attribute::DirectionalLight));
    EXPECT_FALSE(scene.HasAttribute(entity_id, scene::Attribute::SpotLight));
  }
}

TEST(Scene, GetAttribute)
{  
  using namespace avion::core;
  {
    std::uint64_t model_id{100};
    Scene scene(number_objects, mm, tm);
    auto entity_id = scene.CreateEntity("object1", model_id);
    auto result = scene.AddAttribute(entity_id, scene::Attribute::PointLight);

    decltype(auto) attrib = scene.GetAttribute<light::PointLight>(entity_id);
    static_assert(std::is_same_v<AttribRefNonConst<light::PointLight>, decltype(attrib)>);
  }

  {
    std::uint64_t model_id{100};
    Scene scene(number_objects, mm, tm);
    auto entity_id = scene.CreateEntity("object1", model_id);
    auto result = scene.AddAttribute(entity_id, scene::Attribute::PointLight);

    const Scene& sc = scene;
    decltype(auto) attrib = sc.GetAttribute<light::PointLight>(entity_id);
    static_assert(std::is_same_v<AttribRefConst<light::PointLight>, decltype(attrib)>);
  }
}

 