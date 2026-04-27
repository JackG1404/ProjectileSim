cmake_minimum_required(VERSION 3.10)
project(ProjectileSim)

set(CMAKE_TOOLCHAIN_FILE "C:/vcpkg/scripts/buildsystems/vcpkg.cmake")

find_package(SFML 3 COMPONENTS Graphics REQUIRED)

add_executable(ProjectileSim main.cpp)

target_link_libraries(ProjectileSim SFML::Graphics)