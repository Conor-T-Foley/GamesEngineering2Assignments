cmake_minimum_required(VERSION 3.14)
project(golf_game_tests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_Declare(
    SFML
    URL https://github.com/SFML/SFML/archive/refs/tags/3.0.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF)
set(SFML_BUILD_AUDIO ON)
set(SFML_BUILD_NETWORK OFF)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
FetchContent_MakeAvailable(googletest SFML)

enable_testing()

add_library(golf STATIC Ball.cpp Ball.h Level.cpp Level.h Yaml.cpp Yaml.hpp Player.cpp Player.h)
target_include_directories(golf PUBLIC .)
target_link_libraries(golf PUBLIC SFML::Graphics SFML::Audio)

add_executable(golf_tests test/ball_tests.cpp test/level_tests.cpp test/player_tests.cpp)
target_link_libraries(golf_tests PRIVATE golf GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(golf_tests WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})