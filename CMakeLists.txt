cmake_minimum_required(VERSION 3.21)
project(flamebuffer LANGUAGES C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

find_package(SDL3 REQUIRED CONFIG)

add_executable(flamebuffer main.c animation.c)
target_link_libraries(flamebuffer PRIVATE SDL3::SDL3)

if(CMAKE_C_COMPILER_ID MATCHES "^(GNU|Clang|AppleClang)$")
    target_compile_options(flamebuffer PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        # -Werror
        -Wconversion
        -Wformat=2
        -Wstrict-prototypes
    )
elseif(MSVC)
    target_compile_options(flamebuffer PRIVATE /W4 /WX)
endif()
