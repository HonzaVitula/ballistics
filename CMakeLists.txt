cmake_minimum_required(VERSION 3.10)
project(Ballistics)
set(CMAKE_CXX_STANDARD 23)

if(CMAKE_CXX_COMPILER_VERSION VERSION_LESS 12)
  message(FATAL_ERROR "GCC 12 or higher required, found ${CMAKE_CXX_COMPILER_VERSION}")
endif()

find_package(nlohmann_json REQUIRED)

add_subdirectory(src)
add_subdirectory(tests)
