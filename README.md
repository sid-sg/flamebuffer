# flamebuffer

Doom fire animation in SDL3 & C23 using CPU pixel buffer.  A native Wayland backend is planned.
<img width="951" height="720" alt="image" src="https://github.com/user-attachments/assets/68b90cdc-76a2-436a-98a3-d8788b6426bc" />
<img width="320" height="240" alt="flamebuffer-20fps" src="https://github.com/user-attachments/assets/abfc3bf5-6ac4-41c1-9f9a-91fb701becc6" />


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
