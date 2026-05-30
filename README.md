# qt3dcube

Qt Widget application that renders a colorful 3D cube using OpenGL.  
Drag with the left mouse button to rotate the cube freely.

## Requirements

- Qt 6.x (Widgets, OpenGL, OpenGLWidgets modules)
- CMake 3.16+
- A compiler with C++17 support (MSVC, GCC, or Clang)

## Build

```bash
cmake -B build -DCMAKE_PREFIX_PATH=/path/to/Qt6
cmake --build build
```

## Controls

| Input | Action |
|-------|--------|
| Left-drag | Rotate cube |
| Scroll wheel | Zoom in / out |
