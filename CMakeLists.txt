cmake_minimum_required(VERSION 3.16)
project(raytracer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# without this you get an unoptimised build and everything crawls
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

option(NATIVE "tune for this cpu" ON)

find_package(Threads REQUIRED)

add_executable(raytracer
  src/main.cpp
  src/stb_impl.cpp
  src/geom/bvh.cpp
  src/geom/shapes.cpp
  src/render/camera.cpp
  src/render/film.cpp
  src/render/integrator.cpp
  src/render/renderer.cpp
  src/scene/scene.cpp
  src/scene/study.cpp
  src/scene/cornell.cpp
  src/shade/noise.cpp
  src/shade/texture.cpp)

target_include_directories(raytracer SYSTEM PRIVATE external)
target_link_libraries(raytracer PRIVATE Threads::Threads)

if(MSVC)
  target_compile_options(raytracer PRIVATE /W3 /fp:fast)
else()
  target_compile_options(raytracer PRIVATE -Wall -Wextra)
  if(NATIVE)
    target_compile_options(raytracer PRIVATE -march=native)
  endif()
endif()
