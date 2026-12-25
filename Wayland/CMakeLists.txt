cmake_minimum_required(VERSION 3.21)
project(flamebuffer LANGUAGES C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

find_package(PkgConfig REQUIRED)
pkg_check_modules(WAYLAND_CLIENT REQUIRED IMPORTED_TARGET wayland-client)

find_program(WAYLAND_SCANNER NAMES wayland-scanner REQUIRED)

set(XDG_SHELL_XML
    "/usr/share/wayland-protocols/stable/xdg-shell/xdg-shell.xml"
)

set(XDG_SHELL_SOURCE
    "${CMAKE_CURRENT_BINARY_DIR}/xdg-shell-protocol.c"
)

set(XDG_SHELL_HEADER
    "${CMAKE_CURRENT_BINARY_DIR}/xdg-shell-client-protocol.h"
)

add_custom_command(
    OUTPUT
        "${XDG_SHELL_SOURCE}"
        "${XDG_SHELL_HEADER}"

    COMMAND "${WAYLAND_SCANNER}" private-code
            "${XDG_SHELL_XML}" "${XDG_SHELL_SOURCE}"

    COMMAND "${WAYLAND_SCANNER}" client-header
            "${XDG_SHELL_XML}" "${XDG_SHELL_HEADER}"

    DEPENDS "${XDG_SHELL_XML}"
    VERBATIM
)

add_executable(flamebuffer
    main.c
    shm.c
    animation.c
    "${XDG_SHELL_SOURCE}"
    "${XDG_SHELL_HEADER}"
)

target_include_directories(flamebuffer PRIVATE
    "${CMAKE_CURRENT_BINARY_DIR}"
)

target_link_libraries(flamebuffer PRIVATE
    PkgConfig::WAYLAND_CLIENT
    rt
)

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
