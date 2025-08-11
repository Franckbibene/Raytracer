cmake_minimum_required(VERSION 3.10)
project(Raytracer)

set(CMAKE_C_COMPILER gcc)
set(CMAKE_CXX_COMPILER g++)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/lib)

set(CMAKE_CXX_FLAGS_RELEASE "-O3 -march=native")
set(CMAKE_CXX_FLAGS_DEBUG "-g -Wall -Wextra -Werror")

add_subdirectory(common)
add_subdirectory(core/lights/directional)
add_subdirectory(core/lights/point)
add_subdirectory(core/primitives/plane)
add_subdirectory(core/primitives/sphere)
add_subdirectory(core/primitives/triangle)
add_subdirectory(core/primitives/cone)

include_directories(
    ${CMAKE_SOURCE_DIR}/includes
    ${CMAKE_SOURCE_DIR}/includes/settings
    ${CMAKE_SOURCE_DIR}/common/includes
    ${CMAKE_SOURCE_DIR}/common/includes/interfaces
)

file(GLOB_RECURSE SOURCES
    src/*.cpp
    src/settings/*.cpp
    common/src/*.cpp
)

add_executable(raytracer ${SOURCES})

target_link_libraries(raytracer
    PRIVATE
        common
        config++
        sfml-graphics
        sfml-window
        sfml-system
)

add_custom_target(copy_raytracer ALL
    DEPENDS raytracer
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:raytracer> ${CMAKE_SOURCE_DIR}/
    COMMENT "Copying raytracer to project root..."
)
