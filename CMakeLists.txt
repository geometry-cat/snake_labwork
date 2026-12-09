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

# Add warnings as errors and extra warnings so that we can spend less time debugging
if(MSVC)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS)  # So that MSVC doesn't want us to use non cross platform functions
    add_compile_options("/W4" "/WX")
else()
    add_compile_options("-Wall" "-Wextra" "-Werror")
    if(CMAKE_BUILD_TYPE STREQUAL "Debug" AND NOT MINGW)  # Enable address sanitizer
        add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
        add_link_options(-fsanitize=address)
    endif()
endif()

add_executable(snake_labwork src/main.c
        src/input.c
        src/game_state.c
        src/gui.c
)
target_include_directories(${PROJECT_NAME} PRIVATE include)
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)
