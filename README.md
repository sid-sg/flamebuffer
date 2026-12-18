# flamebuffer

Doom fire animation in SDL3 & C23 using CPU pixel buffer. A native Wayland backend is planned.
<img width="320" height="240" alt="flamebuffer-20fps" src="https://github.com/user-attachments/assets/abfc3bf5-6ac4-41c1-9f9a-91fb701becc6" />

## Dependencies

You need CMake 3.21 or newer, a C23-capable C compiler, and the development files for SDL3 and X11. On Fedora, install them with:

```sh
sudo dnf install cmake clang SDL3-devel libX11-devel
```

## Build and run

Run these commands from the repository root. Each implementation has its own CMake project and build directory.

### SDL3

```sh
cmake -S SDL3 -B build/sdl3 -DCMAKE_C_COMPILER=clang -DCMAKE_BUILD_TYPE=Debug
cmake --build build/sdl3
./build/sdl3/flamebuffer
```

### X11

```sh
cmake -S X11 -B build/x11 -DCMAKE_C_COMPILER=clang -DCMAKE_BUILD_TYPE=Debug
cmake --build build/x11
./build/x11/flamebuffer
```

## References

- [Doom fire using SDL3 on YouTube](https://www.youtube.com/watch?v=wDWKUvTKCaw)
- [How DOOM fire was done — Fabien Sanglard](https://fabiensanglard.net/doom_fire_psx/)
- [X11 App in C with Xlib on YouTube](https://www.youtube.com/watch?v=764fnfEb1_c)
- [Xlib Manual](https://tronche.com/gui/x/xlib/)
- [Nearest Neighbour Interpolation](https://kwojcicki.github.io/blog/NEAREST-NEIGHBOUR)
