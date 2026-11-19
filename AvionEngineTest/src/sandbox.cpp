#include "AvionEngineCore/core/engine.hpp"
#include "AvionEngineCore/api/backend/backend.hpp"
#include "AvionEngineCore/core/window.hpp"
#include "AvionEngineCore/core/resource_manager.hpp"
#include "AvionEngineCore/api/backend/IRenderApp.hpp"
#include "AvionEngineCore/core/scene.hpp"

int main([[maybe_unused]] int argc, [[maybe_unused]] char** argv)
{
  using ResourceType = avion::core::resman::ResourceType;
  using Engine = avion::core::engine::Engine;
  
  Engine engine;
  engine.GetResourceManager().RegisterResource(ResourceType::kFont, "fonts");
  engine.GetResourceManager().RegisterResource(ResourceType::kShader, "shaders");
  engine.GetResourceManager().RegisterResource(ResourceType::kModel, "models");

  engine.Init();
  engine.GetBackend().SetColorState({1.f, 0.5f, 0.f, 1.f});

  auto [width, height] = engine.GetWindow().GetSize();
  engine.GetBackend().SetPerspectiveProjection(avion::api::backend::detail::PerspectiveProjection(45.f, width, height, 0.1f, 100.f));
  auto& scene = engine.GetScene();

  // auto backpack = engine.AddEntityToScene("backpack.obj");
  
  // auto entity_backpack = scene.GetEntity(backpack);
  // if (entity_backpack)
  // {
  //   entity_backpack->get().transform.position = glm::vec3(-2.f, 0.f, 0.f);
  // }
  
  auto id_vampire = engine.AddEntityToScene("dancing_vampire.dae");
  auto e_vampire = scene.GetEntity(id_vampire);
  if (e_vampire)
  {
    e_vampire->get().transform.size = glm::vec3(0.025f, 0.025f, 0.025f);
  }

  engine.Run();

  return EXIT_SUCCESS;
}
