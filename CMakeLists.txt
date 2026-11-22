cmake_minimum_required(VERSION 4.3)
project(snake_labwork C)

set(CMAKE_C_STANDARD 11)

include(FetchContent)
FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 6.2
)
FetchContent_MakeAvailable(raylib)

# Add warnings as errors and extra warnings so that we can spend less time debugging why our code doesn't link
if(MSVC)
    add_compile_options("/W4" "/WX")
else()
    add_compile_options("-Wall" "-Wextra" "-Werror")
endif()

add_executable(snake_labwork src/main.c
        src/input.c)
target_include_directories(${PROJECT_NAME} PRIVATE include)
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)
