cmake_minimum_required(VERSION 3.10)
project(Ballistics)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_COMPILER g++)

find_package(nlohmann_json REQUIRED)

add_library(ballistics_lib STATIC ballistics.cpp)
target_include_directories(ballistics_lib PUBLIC ${CMAKE_SOURCE_DIR}/include PRIVATE /usr/include)
target_link_libraries(ballistics_lib PRIVATE nlohmann_json::nlohmann_json)
target_precompile_headers(ballistics_lib PRIVATE <entt/entt.hpp> <nlohmann/json.hpp>)

add_executable(ballistics main.cpp)
target_link_libraries(ballistics PRIVATE ballistics_lib)

