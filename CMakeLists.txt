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

add_executable(snake_labwork src/main.c
        src/input.c
        src/include/game_state.h
        src/include/input.h)
target_include_directories(${PROJECT_NAME} PRIVATE src/include)
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)
