cmake_minimum_required(VERSION 3.21)
project(flamebuffer LANGUAGES C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

find_package(PkgConfig REQUIRED)
pkg_check_modules(WAYLAND_CLIENT REQUIRED IMPORTED_TARGET wayland-client)

add_executable(flamebuffer main.c shm.c)
target_link_libraries(flamebuffer PRIVATE PkgConfig::WAYLAND_CLIENT)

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
