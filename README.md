# flamebuffer

A C project for exploring framebuffer graphics, starting with SDL3 and a flame animation. A native Linux implementation for Wayland is planned for later.

## Dependencies

You need CMake 3.21 or newer, a C23-capable C compiler, and SDL3 development files. On Fedora, install them with:

```sh
sudo dnf install cmake clang SDL3-devel
```

## Build and run

From the repository root:

```sh
cmake -S . -B build -DCMAKE_C_COMPILER=clang -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/flamebuffer
```
