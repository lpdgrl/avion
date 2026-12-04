#include <gtest/gtest.h>

#include <string_view>
#include <vector>

#include "AvionEngineCore/core/scene.hpp"
#include "AvionEngineCore/core/SceneSubsystem/SceneWrapper.hpp"

#include "AvionEngineCore/core/ModelManager/ModelManager.hpp"
#include "AvionEngineCore/core/TextureManager/TextureManager.hpp"

template <typename Tp>
using AttribRefNonConst = std::optional<std::reference_wrapper<Tp>>;

template <typename Tp>
using AttribRefConst = std::optional<std::reference_wrapper<const Tp>>;

using EntityRefNonConst = std::optional<std::reference_wrapper<avion::core::scene::Entity>>;
using EntityRefConst = std::optional<std::reference_wrapper<const avion::core::scene::Entity>>;
using EntityStorage = std::vector<avion::core::scene::Entity>;

// GLOBAL VARIABLE !!!
constexpr std::size_t number_objects{10};;

TEST(Scene, CreateEntity)
{
  using namespace avion::core;
  {
    std::uint64_t model_id{100};
    Scene scene(number_objects);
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

TEST(Scene, GetEntity)
{
  using namespace avion::core;
  {
    std::uint64_t model_id{100};
    Scene scene(number_objects);
    auto entity_id = scene.CreateEntity("object1", model_id);
    EXPECT_EQ(entity_id, 1);

    auto entity = scene.GetEntity(entity_id);
    EXPECT_TRUE(entity.has_value());
    EXPECT_EQ(entity.value().get().entity_id, 1);

    // TODO: добавь проверку имени объекта и модели

    static_assert(std::is_same_v<EntityRefNonConst, decltype(entity)>);
    static_assert(!(std::is_same_v<EntityRefConst, decltype(entity)>));

    std::uint64_t fake_entity{10};
    auto bad_entity = scene.GetEntity(fake_entity);
    EXPECT_FALSE(bad_entity.has_value());
  }

  {
    std::uint64_t model_id{100};
    Scene scene(number_objects);
    auto entity_id = scene.CreateEntity("object1", model_id);
    EXPECT_EQ(entity_id, 1);

    const Scene& ref_scene = scene;
    auto entity = ref_scene.GetEntity(entity_id);
    EXPECT_TRUE(entity.has_value());
    EXPECT_EQ(entity.value().get().entity_id, 1);

    static_assert(std::is_same_v<EntityRefConst, decltype(entity)>);
    static_assert(!(std::is_same_v<EntityRefNonConst, decltype(entity)>));
  }
}

TEST(Scene, RemoveEntity)
{
  using namespace avion::core;
  {
    std::uint64_t model_id{100};
    Scene scene(number_objects);
    auto entity_id = scene.CreateEntity("object1", model_id);
    EXPECT_EQ(scene.GetModelID(entity_id).value_or(0), model_id);

    auto result_rm_entity = scene.RemoveEntity(entity_id);
    EXPECT_TRUE(result_rm_entity);

    auto result_rm_model_id = scene.GetModelID(entity_id);
    EXPECT_FALSE(result_rm_model_id.has_value());

    std::uint64_t fake_entity{100};
    auto result_fake = scene.RemoveEntity(fake_entity);
    EXPECT_FALSE(result_fake);

    entity_id = scene.CreateEntity("object2", model_id);
    auto entity =  scene.GetEntity(entity_id);
    EXPECT_TRUE(entity.has_value() && entity.value().get().entity_id == entity_id);
    EXPECT_EQ(entity.value().get().entity_id, 2);
    
    auto result_add_attribute = scene.AddAttribute(entity_id, scene::Attribute::PointLight);
    EXPECT_TRUE(result_add_attribute);
    
    auto point_light_attr = scene.GetAttribute<light::PointLight>(entity_id);
    EXPECT_TRUE(point_light_attr.has_value());

    result_rm_entity = scene.RemoveEntity(entity_id);
    EXPECT_TRUE(result_rm_entity);

    result_rm_model_id = scene.GetModelID(entity_id);
    EXPECT_FALSE(result_rm_model_id.has_value());

    point_light_attr = scene.GetAttribute<light::PointLight>(entity_id);
    EXPECT_FALSE(point_light_attr.has_value());
  }
}

TEST(Scene, GetModelID)
{
  using namespace avion::core;
  {
    std::uint64_t model_id{100};
    Scene scene(number_objects);
    auto entity_id = scene.CreateEntity("object1", model_id);

    EXPECT_EQ(scene.GetModelID(entity_id).value_or(0), model_id);
    EXPECT_TRUE(scene.GetModelID(entity_id).has_value());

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

TEST(Scene, AddAttribute)
{
  using namespace avion::core;
  {
    std::uint64_t model_id{100};
    Scene scene(number_objects);
    auto entity_id = scene.CreateEntity("PointLight", model_id);
    auto result = scene.AddAttribute(entity_id, scene::Attribute::PointLight);
    EXPECT_TRUE(result);
    EXPECT_TRUE(scene.HasAttribute(entity_id, scene::Attribute::PointLight));

    EXPECT_FALSE(scene.AddAttribute(entity_id, scene::Attribute::PointLight));
    EXPECT_FALSE(scene.AddAttribute(entity_id, scene::Attribute::DirectionalLight));

    EXPECT_FALSE(scene.AddAttribute(42u, scene::Attribute::PointLight));    
  }
}

TEST(Scene, HasAttribute)
{
  using namespace avion::core;
  {
    std::uint64_t model_id{100};
    Scene scene(number_objects);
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
    Scene scene(number_objects);
    auto entity_id = scene.CreateEntity("object1", model_id);
    AV_ATTR_MAYBE_UNUSED auto result = scene.AddAttribute(entity_id, scene::Attribute::PointLight);

    AV_ATTR_MAYBE_UNUSED decltype(auto) attrib = scene.GetAttribute<light::PointLight>(entity_id);
    static_assert(std::is_same_v<AttribRefNonConst<light::PointLight>, decltype(attrib)>);
  }

  {
    std::uint64_t model_id{100};
    Scene scene(number_objects);
    auto entity_id = scene.CreateEntity("object1", model_id);
    AV_ATTR_MAYBE_UNUSED auto result = scene.AddAttribute(entity_id, scene::Attribute::PointLight);

    const Scene& sc = scene;
    AV_ATTR_MAYBE_UNUSED decltype(auto) attrib = sc.GetAttribute<light::PointLight>(entity_id);
    static_assert(std::is_same_v<AttribRefConst<light::PointLight>, decltype(attrib)>);
  }
}

TEST(Scene, RemoveAttribute)
{
   using namespace avion::core;
  {
    std::uint64_t model_id{100};
    Scene scene(number_objects);
    auto entity_id = scene.CreateEntity("object1", model_id);
    auto result_add_attrib = scene.AddAttribute(entity_id, scene::Attribute::PointLight);
    EXPECT_TRUE(result_add_attrib);

    AV_ATTR_MAYBE_UNUSED decltype(auto) attrib_point_light = scene.GetAttribute<light::PointLight>(entity_id);
    static_assert(std::is_same_v<AttribRefNonConst<light::PointLight>, decltype(attrib_point_light)>);

    auto result_rm_attrib = scene.RemoveAttribute(entity_id, scene::Attribute::PointLight);
    EXPECT_TRUE(result_rm_attrib);

    attrib_point_light = scene.GetAttribute<light::PointLight>(entity_id);
    EXPECT_FALSE(attrib_point_light.has_value());

    result_rm_attrib = scene.RemoveAttribute(entity_id, scene::Attribute::PointLight);
    EXPECT_FALSE(result_rm_attrib);
    
    result_rm_attrib = scene.RemoveAttribute(entity_id, scene::Attribute::DirectionalLight);
    EXPECT_FALSE(result_rm_attrib);

    result_add_attrib = scene.AddAttribute(entity_id, scene::Attribute::DirectionalLight);
    EXPECT_TRUE(result_add_attrib);
    
    result_rm_attrib = scene.RemoveAttribute(entity_id, scene::Attribute::DirectionalLight);
    EXPECT_TRUE(result_rm_attrib);
    
    decltype(auto) attrib_dir_light = scene.GetAttribute<light::DirectionalLight>(entity_id);
    EXPECT_FALSE(attrib_dir_light.has_value());
  }
}

TEST(Scene, GetEntities)
{
  using namespace avion::core;
 
  {
    std::uint64_t model_id{100};
    Scene scene(number_objects);
    AV_ATTR_MAYBE_UNUSED auto entity_id = scene.CreateEntity("object1", model_id);

    AV_ATTR_MAYBE_UNUSED auto& entities = scene.GetEntities();
    static_assert(std::is_same_v<EntityStorage&, decltype(entities)>);

    AV_ATTR_MAYBE_UNUSED const auto& const_entities = scene.GetEntities();
    static_assert(std::is_same_v<const EntityStorage&, decltype(const_entities)>);
  }
}

TEST(Scene, GetAttributesNonConst)
{
  using namespace avion::core;
  {
    std::uint64_t num_point_lights{11};
    std::uint64_t num_directional_lights{5};
    std::uint64_t num_spot_lights{20};
    std::uint64_t model_id{100};
    Scene scene(number_objects);
    auto entity_id = scene.CreateEntity("object1", model_id);
    auto result_add_attrib = scene.AddAttribute(entity_id, scene::Attribute::PointLight);
    EXPECT_TRUE(result_add_attrib);

    for (std::size_t i = 0; i < 10; ++i)
    {
      entity_id = scene.CreateEntity("object" + std::to_string(i), model_id + i);
      result_add_attrib = scene.AddAttribute(entity_id, scene::Attribute::PointLight);
    }

    auto attributes_point_light = scene.GetAttributes<light::PointLight>();
    EXPECT_EQ(attributes_point_light.size(), num_point_lights);

    for (std::size_t i = 0; i < 5; ++i)
    {
      entity_id = scene.CreateEntity("object" + std::to_string(i), model_id + i);
      result_add_attrib = scene.AddAttribute(entity_id, scene::Attribute::DirectionalLight);
    }
    auto attributes_directional_light = scene.GetAttributes<light::DirectionalLight>();
    EXPECT_EQ(attributes_directional_light.size(), num_directional_lights);

    for (std::size_t i = 0; i < 20; ++i)
    {
      entity_id = scene.CreateEntity("object" + std::to_string(i), model_id + i);
      result_add_attrib = scene.AddAttribute(entity_id, scene::Attribute::SpotLight);
    }
    auto attributes_spot_light = scene.GetAttributes<light::SpotLight>();
    EXPECT_EQ(attributes_spot_light.size(), num_spot_lights);
  }
}

TEST(Scene, GetAttributesConst)
{
  using namespace avion::core;
  {
    std::uint64_t model_id{100};
    Scene scene(number_objects);
    auto entity_id = scene.CreateEntity("object1", model_id);
    auto result_add_attrib = scene.AddAttribute(entity_id, scene::Attribute::PointLight);
    EXPECT_TRUE(result_add_attrib);

    const Scene& const_scene = scene;

    decltype(auto) attributes_point_light = const_scene.GetAttributes<light::PointLight>();
    static_assert(std::is_same_v<std::vector<std::reference_wrapper<const light::PointLight>>, decltype(attributes_point_light)>);

  }
}