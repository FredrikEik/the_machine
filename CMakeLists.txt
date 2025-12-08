cmake_minimum_required(VERSION 3.16)
project(the_machine C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

find_package(glfw3 3.3 REQUIRED)

add_subdirectory(external/glm)

set_source_files_properties(src/glad.c PROPERTIES LANGUAGE C)

set(src_dir    "${CMAKE_SOURCE_DIR}/src")
set(render_dir "${CMAKE_SOURCE_DIR}/src/renderer")
set(core_dir   "${CMAKE_SOURCE_DIR}/src/core")
set(game_dir   "${CMAKE_SOURCE_DIR}/src/game")
set(utils_dir  "${CMAKE_SOURCE_DIR}/src/utils")

add_executable(the_machine
    ${src_dir}/main.cpp
    ${src_dir}/glad.c
    ${render_dir}/renderer.cpp
    ${render_dir}/shader.cpp
    ${render_dir}/mesh.cpp
    ${render_dir}/graphic_factory.cpp
    ${render_dir}/geometry.cpp
    ${render_dir}/texture.cpp
    ${render_dir}/stb_image_impl.cpp
    ${game_dir}/rng.cpp
    ${game_dir}/game.cpp
    ${game_dir}/game_base.cpp
    ${game_dir}/symbols.cpp
    ${core_dir}/window.cpp
    ${core_dir}/application.cpp
    ${utils_dir}/file.cpp

)

target_include_directories(the_machine PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(
    the_machine
    glfw
    glm
)