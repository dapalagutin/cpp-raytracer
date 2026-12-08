#pragma once

#include <raytracing/geometry/include/vector.h>

struct Vertex {
    const Vector* position = nullptr;
    const Vector* normal = nullptr;
};
