cmake_minimum_required(VERSION 3.10.0)
project(Lazarus VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(Lazarus main.cpp Entity.cpp LuaManager.cpp EntityManager.cpp RegistryManager.cpp)

include(FetchContent)

FetchContent_Declare(Luau
    GIT_REPOSITORY https://github.com/luau-lang/luau.git
    GIT_TAG 0.740
)

FetchContent_MakeAvailable(Luau)

add_subdirectory(LazarusVisual)

target_link_libraries(Lazarus PRIVATE Luau.VM Luau.Compiler LazarusVisual)
target_compile_options(Lazarus PRIVATE -fsanitize=address)
target_link_options(Lazarus PRIVATE -fsanitize=address)

target_compile_options(Lazarus PRIVATE
    -g
    -O0
)