cmake_minimum_required(VERSION 3.20)

set(ENGINE_PROJECT_NAME AvionEngineCore)
set(CMAKE_COLOR_DIAGNOSTICS ON)
# find_package(Freetype REQUIRED)
# find_package(glfw3 REQUIRED)

include(FetchContent)

FetchContent_Declare(
  glaze
  GIT_REPOSITORY https://github.com/stephenberry/glaze.git
  GIT_TAG main
  GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(glaze)

SET(CMAKE_EXE_LINKER_FLAGS "-v")

SET(GLFW_DIR libs/glfw)
SET(ASSIMP_DIR libs/assimp)

add_subdirectory(${GLFW_DIR})

SET(ASSIMP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
SET(ASSIMP_BUILD_ALL_IMPORTERS_BY_DEFAULT OFF)
SET(ASSIMP_BUILD_OBJ_IMPORTER ON)
SET(ASSIMP_BUILD_FBX_IMPORTER ON)
SET(ASSIMP_BUILD_COLLADA_IMPORTER ON)

SET(ASSIMP_BUILD_ALL_EXPORTERS_BY_DEFAULT OFF)
SET(ASSIMP_BUILD_OBJ_EXPORTER ON)
SET(ASSIMP_BUILD_FBX_EXPORTER ON)

SET(ASSIMP_INSTALL OFF)
SET(ASSIMP_INSTALL_PDB OFF)
SET(ASSIMP_BUILD_ASSIMP_VIEW OFF)

# !!! BECAUSE NOT FIND unzip.h on Arch Linux
SET(ASSIMP_BUILD_ZLIB ON)

add_subdirectory(${ASSIMP_DIR})

add_library(${ENGINE_PROJECT_NAME} SHARED
  src/AvionEngineCore/api/backend/backend.cpp
  src/AvionEngineCore/api/opengl/opengl_renderer.cpp
  src/AvionEngineCore/api/opengl/types/OpenglBuffer.cpp
  src/AvionEngineCore/api/opengl/types/OpenglTexture2D.cpp
  src/AvionEngineCore/api/opengl/types/OpenglFrameBuffer.cpp
  src/AvionEngineCore/api/opengl/types/GLShaderProgram.cpp
  src/AvionEngineCore/api/opengl/types/GLShader.cpp
  src/AvionEngineCore/api/opengl/types/GLText.cpp
  src/AvionEngineCore/api/opengl/OpenglUtils.cpp

  src/AvionEngineCore/logger/logger.cpp

  src/AvionEngineCore/renderer/scene_renderer.cpp
  src/AvionEngineCore/renderer/shader.cpp
  src/AvionEngineCore/renderer/camera.cpp
  src/AvionEngineCore/renderer/model.cpp
  src/AvionEngineCore/renderer/mesh.cpp

  src/AvionEngineCore/core/engine.cpp
  src/AvionEngineCore/core/Engine/EngineImpl.cpp
  src/AvionEngineCore/core/Config/ConfigUtils.cpp

  src/AvionEngineCore/core/scene.cpp
  src/AvionEngineCore/core/texture.cpp
  src/AvionEngineCore/core/window.cpp
  src/AvionEngineCore/core/light.cpp
  src/AvionEngineCore/core/material.cpp
  src/AvionEngineCore/core/resource_manager.cpp

  src/AvionEngineCore/core/Serialization/SceneSerialization.cpp

  src/AvionEngineCore/core/Assimp/AssimpModelLoader.cpp
  src/AvionEngineCore/core/Assimp/AssimpModelLoaderImpl.cpp

  src/AvionEngineCore/core/Animation/Bone.cpp
  src/AvionEngineCore/core/Animation/Animator.cpp

  src/AvionEngineCore/core/ModelManager/ModelManager.cpp
  src/AvionEngineCore/core/ModelManager/PrimitiveModel.cpp
  src/AvionEngineCore/core/ModelManager/Detail/Utils.cpp

  src/AvionEngineCore/core/TextureManager/TextureManager.cpp

  src/AvionEngineCore/core/Common/CameraProxy.cpp
  src/AvionEngineCore/core/Common/EventQueue.cpp

  src/AvionEngineCore/core/FileSystem/FileReader.cpp

  src/AvionEngineCore/core/ResourceManager/FileWatcher.cpp
  src/AvionEngineCore/core/ResourceManager/AssetSystem.cpp

  src/AvionEngineCore/core/RenderSubsystem/ResourceRenderSubsystem.cpp
  src/AvionEngineCore/core/RenderSubsystem/DecoratorRenderSubsystem.cpp

  src/AvionEngineCore/core/SceneSubsystem/SceneWrapper.cpp

  src/AvionEngineCore/controller/controller.cpp

  # src/AvionEngineCore/core/Memory/MemoryUtils.cpp

  src/AvionEngineCore/external/glad.c
  src/AvionEngineCore/external/stb.c
)

add_library(Avion::Engine ALIAS ${ENGINE_PROJECT_NAME})

target_include_directories(${ENGINE_PROJECT_NAME} 
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/includes
)

find_package(Freetype)

target_link_libraries(${ENGINE_PROJECT_NAME} 
    PUBLIC
        Freetype::Freetype
        glfw
        assimp
)

target_link_libraries(${ENGINE_PROJECT_NAME}
  PUBLIC
    AvionMath
)

target_link_libraries(${ENGINE_PROJECT_NAME}
  PUBLIC
    glaze::glaze
)

target_compile_features(${ENGINE_PROJECT_NAME} PUBLIC cxx_std_26)
# target_compile_options(${ENGINE_PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic -Wreorder)
# target_compile_options(${ENGINE_PROJECT_NAME} PRIVATE -O3)

# target_compile_options(${ENGINE_PROJECT_NAME} PRIVATE -fconcepts-diagnostics-depth=4)

# message(STATUS "FINAL include dirs:")
# get_target_property(tmp_inc ${ENGINE_PROJECT_NAME} INCLUDE_DIRECTORIES)
# message(STATUS "${tmp_inc}")

# get_target_property(math_includes
#     AvionMath INTERFACE_INCLUDE_DIRECTORIES
# )

# message(STATUS "Math includes: ${math_includes}")
