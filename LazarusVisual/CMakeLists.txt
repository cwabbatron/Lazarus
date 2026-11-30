cmake_minimum_required(VERSION 3.10.0)
project(LazarusVisual VERSION 0.1.0 LANGUAGES C CXX)


add_library(LazarusVisual STATIC main.cpp Shader.cpp RenderableObject.cpp stb_image.cpp)

add_library(glad STATIC
    glad/src/glad.c
)

target_include_directories(glad
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/glad/include
)

target_compile_options(LazarusVisual PRIVATE -fsanitize=address)
target_link_options(LazarusVisual PRIVATE -fsanitize=address)


include(FetchContent)

FetchContent_Declare(
    GLFW
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.5.1
)
FetchContent_MakeAvailable(GLFW)

FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.3
)
FetchContent_MakeAvailable(glm)

cmake_policy(SET CMP0072 NEW)

find_package(OpenGL REQUIRED)

target_link_libraries(LazarusVisual PRIVATE glfw OpenGL::GL glad glm)

