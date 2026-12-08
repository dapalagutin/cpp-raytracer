#pragma once

#include <raytracing/scene-reader/include/material.h>
#include <raytracing/geometry/include/sphere.h>
#include <raytracing/geometry/include/triangle.h>

#include <array>
#include <cstddef>

struct Object {
    const Material* material = nullptr;
    Triangle polygon;

    std::array<const Vector*, 3> normals = {nullptr, nullptr, nullptr};

    const Vector* GetNormal(size_t index) const {
        return normals[index];
    };
};

struct SphereObject {
    const Material* material = nullptr;
    Sphere sphere;
};
