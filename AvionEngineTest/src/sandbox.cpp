#include "AvionEngineCore/core/engine.hpp"
#include "AvionEngineCore/core/Config/ConfigUtils.hpp"
#include "AvionEngineCore/core/Config/EngineConfig.hpp"
#include "AvionEngineCore/api/backend/backend.hpp"
#include "AvionEngineCore/core/window.hpp"
#include "AvionEngineCore/api/backend/IRenderApp.hpp"
#include "AvionEngineCore/core/scene.hpp"
#include "AvionEngineCore/core/SceneSubsystem/SceneWrapper.hpp"
#include "AvionEngineCore/core/SceneSubsystem/Attribute.hpp"
#include "AvionEngineCore/core/ModelManager/ModelManager.hpp"
#include "AvionEngineCore/core/ResourceManager/AssetSystem.hpp"

class App : public avion::core::common::IRenderApp
{
  public:
    App(avion::core::scene::SceneWrapper& scene);
    ~App() override = default;

    void Render() override;
    void Update();
  private:
    avion::core::scene::SceneWrapper& m_scene;
};

App::App(avion::core::scene::SceneWrapper& scene)
: m_scene(scene)
{

}

void App::Render() 
{
  Update();
}

void App::Update()
{
  auto entity_backpack = m_scene.GetEntity(1);
  if (entity_backpack)
  {
    auto r = std::sin(-2.f) * glfwGetTime();
    entity_backpack.value().transform.position = glm::vec3(r, 0.f, 0.f);
  }

  // auto entity_backpack1 = m_scene.GetEntity(5);
  // if (entity_backpack1)
  // {
  //   auto r = std::sin(2.f) * glfwGetTime();
  //   entity_backpack1.value().transform.position = glm::vec3(r, 0.f, 0.f);
  // }
  // auto result = m_scene.GetAttribute<avion::core::light::PointLight>(2);
  // if (result)
  // {
  //   auto r = std::sin(2.f) * glfwGetTime();
  //   avion::core::light::PointLight& light = result.value();
  //   light.diffuse.x = r;
  // }
}

int main([[maybe_unused]] int argc, [[maybe_unused]] char** argv)
{
  namespace avc = avion::core;
  using ResourceType = avc::resman::ResourceType;
  using Engine = avc::engine::Engine;

  try 
  { 
    const std::filesystem::path project_dir = PROJECT_ROOT;
    const std::filesystem::path config_dir = "assets/config/engine.cfg";

    avion::core::config::EngineConfig engine_config(std::move(
    avion::core::config::ReadConfig(project_dir / config_dir)));
    Engine engine(project_dir, engine_config);

    engine.GetAssetSystem().IndexFiles("models");
    engine.GetAssetSystem().IndexFiles("shaders");
    engine.GetAssetSystem().IndexFiles("fonts");

    engine.Init();
    engine.GetBackend().SetColorState({1.f, 0.5f, 0.f, 1.f});

    auto [width, height] = engine.GetWindow().GetSize();
    engine.GetBackend().SetPerspectiveProjection(avion::api::backend::detail::PerspectiveProjection(45.f, width, height, 0.1f, 100.f));
    auto& scene = engine.GetScene();
    auto scene_wrapper = engine.GetSceneWrapper();

    auto backpack = scene_wrapper.AddEntityToScene(engine, "backpack.obj");
    auto entity_backpack = scene_wrapper.GetEntity(backpack);
    if (entity_backpack)
    {
      entity_backpack.value().transform.position = glm::vec3(-2.f, 0.f, 0.f);
    }
    
    auto point_light = scene_wrapper.AddEntityToScene(engine, "cube.obj");
    auto r = scene_wrapper.AddAttributeToEntity(point_light, avion::core::scene::Attribute::PointLight);
    
    const std::vector<avion::core::modelmanager::detail::TextureSource> raw_texture = 
    {
      {
      .type = avion::core::modelmanager::detail::TextureSource::TextureType::kDiffuse, 
      .path = "/home/lpdgrl/Project/code/avion/assets/textures/concrete.png"
      },
    };

    auto cube_id = scene_wrapper.AddEntityToScene(engine, "cube", raw_texture);
    auto cube_entity = scene_wrapper.GetEntity(cube_id);
    if (cube_entity)
    {
      cube_entity.value().transform.position = glm::vec3(0.f, 3.f, 0.f);
    }

    cube_id = scene_wrapper.AddEntityToScene(engine, "plane", {
      {   
        .type = avion::core::modelmanager::detail::TextureSource::TextureType::kDiffuse, 
        .path = "/home/lpdgrl/Project/code/avion/assets/textures/grass.png"
      }
    });

    cube_entity = scene_wrapper.GetEntity(cube_id);
    if (cube_entity)
    {
      cube_entity.value().transform.position = glm::vec3(2.f, 3.f, 0.f);
    }

    auto backpack1 = scene_wrapper.AddEntityToScene(engine, "backpack.obj");
    auto entity_backpack1 = scene_wrapper.GetEntity(backpack1);
    if (entity_backpack1)
    {
      entity_backpack1.value().transform.position = glm::vec3(4.f, 0.f, 0.f);
    }
    
    auto id_vampire = scene_wrapper.AddEntityToScene(engine, "dancing_vampire.dae");
    auto e_vampire = scene_wrapper.GetEntity(id_vampire);
    if (e_vampire)
    {
      e_vampire.value().transform.size = glm::vec3(1.f, 1.f, 1.f);
      e_vampire.value().transform.position = glm::vec3(5.f, 1.f, 0.f);
    }

    auto id_dancing_women = scene_wrapper.AddEntityToScene(engine, "dancing.fbx");
    auto entity_dancing_women = scene_wrapper.GetEntity(id_dancing_women);
    if (entity_dancing_women.has_value())
    {
      entity_dancing_women.value().transform.size = glm::vec3(0.025f, 0.025f, 0.025f);
      entity_dancing_women.value().transform.position = glm::vec3(10.f, 2.f, 0.f);
    }

    engine.AddRenderApp(std::make_unique<App>(scene_wrapper));
    engine.Run();
  }
  catch (const std::exception& e)
  {
    AV_LOG_ERROR(e.what());
    std::exit(1);
  }
 

  return EXIT_SUCCESS;
}
