cmake_minimum_required(VERSION 3.20)
project(AvionCoreTests)

set(CMAKE_COLOR_DIAGNOSTICS ON)
set(CTEST_COLOR)

add_executable(AvionCoreTests
  src/ResourceManagerTests.cpp
  src/ResourceRenderSubsystemTests.cpp
  src/SerializationTests.cpp
  src/EngineTests.cpp
  src/MiCounterTests.cpp
  src/SceneTests.cpp
  src/AssetSystemTests.cpp
  src/core/config/ConfigTests.cpp
)

target_compile_definitions(AvionCoreTests PRIVATE AVION_TEST_ASSETS_DIR="${CMAKE_SOURCE_DIR}/assets")

target_link_libraries(AvionCoreTests
  PRIVATE
    AvionEngineCore
    GTest::gtest_main
)

include(GoogleTest)

gtest_discover_tests(AvionCoreTests)
