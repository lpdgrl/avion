#include "AvionEngineCore/core/engine.hpp"
#include "AvionEngineCore/api/backend/backend.hpp"
#include "AvionEngineCore/core/window.hpp"
#include "AvionEngineCore/core/resource_manager.hpp"
#include "AvionEngineCore/api/backend/IRenderApp.hpp"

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
  
  auto entity_id = engine.AddEntityToScene("backpack.obj");
  
  engine.Run();

  return EXIT_SUCCESS;
}
