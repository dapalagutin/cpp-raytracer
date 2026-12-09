# CPU Ray Tracer

A C++23 renderer that traces rays through OBJ/MTL scenes and writes the result as a PNG.

## Example render

![Reflective spheres above a checkerboard floor](assets/checkerboard-spheres.jpg)

[Crystal Gallery, 960 × 720](raytracing/tracer/my_crystal_gallery.png)

## Features

- Loads vertices, vertex normals, polygon faces and materials. Polygon faces are split into triangles.
- Computes Phong lighting, shadows, recursive reflections and refractions. The full-color render applies tone mapping and gamma correction.
- Exposes full-color, depth and surface-normal rendering through the C++ API.

## Build and test

Use a C++23 compiler, CMake 3.25 or newer, and libpng development headers. The test build uses Catch2 3.13 or newer. If CMake cannot find an installed copy, it fetches Catch2 v3.13.0 using Git.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

CTest runs geometry, scene-reader and image tests. The image suite compares four rendered scenes with their reference PNGs.

For an offline test build, add `-DFETCHCONTENT_SOURCE_DIR_CATCH2=/path/to/Catch2` to the configure command and point it to a local Catch2 v3.13.0 source checkout. To build just the library, configure with `-DBUILD_TESTING=OFF`.

## Render a scene

Link the CMake target `raytracer` from a C++ application. For example, from a program launched at the repository root, render one of the bundled scenes with the following code.

```cpp
#include <raytracing/tracer/include/render.h>

int main() {
    const CameraOptions camera{
        .screen_width = 500,
        .screen_height = 500,
        .look_from = {-0.5, 1.5, 0.98},
        .look_to = {0, 1, 0},
    };
    const RenderOptions options{.depth = 4, .mode = RenderMode::kFull};
    auto image = Render("raytracing/tracer/tests/data/classic_box/CornellBox.obj", camera, options);
    image.Write("cornell-box.png");
}
```

In addition to OBJ geometry, the reader supports `S x y z radius` for spheres and `P x y z r g b` for point lights. In MTL files, `al a b c` sets the weights of local lighting, reflection and refraction.

## File guide

Paths in the table are relative to the named folder. A `.*` entry covers the header in `include/` and its matching source in `src/` where both exist.

| Folder | File | Purpose |
| --- | --- | --- |
| [`tracer`](raytracing/tracer) | `render.*` | Public `Render` API, ray traversal, shading, and image post-processing. |
| | `camera.*` | Camera coordinate frame and primary rays through pixel centers. |
| | `include/options/camera_options.h` | Image dimensions, field of view, and camera position and target. |
| | `include/options/render_options.h` | Recursion limit and full-color, depth, or normal output. |
| | `tests/commons.h` | Pixel comparison with reference images. |
| | `tests/test_asan.cpp`, `tests/test_release.cpp` | Reference-image suite registered in CTest and additional rendering scenarios, respectively. |
| | `tests/data/`, `my_*.png` | Input scenes, reference fixtures, and example renders. |
| [`scene-reader`](raytracing/scene-reader) | `scene.*` | Reads OBJ geometry and builds the scene's collection of objects, materials, and lights. |
| | `material.*` | Material properties and MTL parsing. |
| | `object.*` | Triangle and sphere objects with material and normal references. |
| | `include/light.h`, `include/vertex.h` | Point-light and vertex data. |
| | `utils.*`, `tests/test.cpp` | Utility translation unit and scene-reading tests. |
| [`geometry`](raytracing/geometry) | `geometry.*` | Ray–primitive intersections, reflection, refraction, and barycentric coordinates. |
| | `intersection.*` | Hit position, normal, and distance. |
| | `vector.*`, `matrix.*` | Vector operations and matrix transformations. |
| | `ray.*`, `sphere.*`, `triangle.*` | Geometric primitives. |
| | `tests/test.cpp` | Unit tests for geometry and ray intersections. |
| [`utils`](utils) | `image.h`, `utils.h`, `dist.h` | PNG I/O via libpng, test helpers, and integer sampling. |
| Repository root | [`CMakeLists.txt`](CMakeLists.txt) | C++23 library target and three CTest suites. |
