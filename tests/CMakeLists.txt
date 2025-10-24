cmake_minimum_required(VERSION 3.10)
project(tests_ballistics)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_COMPILER g++)

find_package(nlohmann_json REQUIRED)
find_package(Catch2 REQUIRED)

add_executable(tests tests.cpp)
target_link_libraries(tests PRIVATE ballistics_lib Catch2::Catch2WithMain)
target_include_directories(tests PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_precompile_headers(tests PRIVATE <catch2/catch.hpp> <entt/entt.hpp> <nlohmann/json.hpp>)

