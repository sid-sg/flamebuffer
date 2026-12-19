<h1 align="center">flamebuffer</h1>

<p align="center">
<img width="320" height="240" alt="flamebuffer-20fps" src="https://github.com/user-attachments/assets/abfc3bf5-6ac4-41c1-9f9a-91fb701becc6" />
</p>

<p align="center">Doom fire animation in SDL3 and X11 using CPU rendering with C23.</p>

## Build and run

Each backend requires CMake 3.21 or newer and a C23-capable compiler. Install the dependencies for the backend you want to build, then run its build commands from the repository root.

### SDL3

On Fedora, install the SDL3 build dependencies.

```sh
sudo dnf install cmake clang SDL3-devel
```

```sh
cmake -S SDL3 -B build/sdl3 -DCMAKE_C_COMPILER=clang -DCMAKE_BUILD_TYPE=Debug
cmake --build build/sdl3
./build/sdl3/flamebuffer
```

### X11

On Fedora, install the X11 build dependencies.

```sh
sudo dnf install cmake clang libX11-devel
```

```sh
cmake -S X11 -B build/x11 -DCMAKE_C_COMPILER=clang -DCMAKE_BUILD_TYPE=Debug
cmake --build build/x11
./build/x11/flamebuffer
```

### Wayland

On Fedora, install the Wayland client development files and `pkg-config`:

```sh
sudo dnf install cmake clang wayland-devel pkgconf-pkg-config
```

```sh
cmake -S wayland -B build/wayland -DCMAKE_C_COMPILER=clang -DCMAKE_BUILD_TYPE=Debug
cmake --build build/wayland
./build/wayland/flamebuffer
```

Run it from a Wayland session. The backend currently checks that it can connect to the compositor, prints `Connection established!`, and exits.

## References

- [Doom fire using SDL3 on YouTube](https://www.youtube.com/watch?v=wDWKUvTKCaw)
- [How DOOM fire was done — Fabien Sanglard](https://fabiensanglard.net/doom_fire_psx/)
- [X11 App in C with Xlib on YouTube](https://www.youtube.com/watch?v=764fnfEb1_c)
- [Xlib Manual](https://tronche.com/gui/x/xlib/)
- [Nearest Neighbour Interpolation](https://kwojcicki.github.io/blog/NEAREST-NEIGHBOUR)
- [Wayland Book](https://wayland-book.com/)
