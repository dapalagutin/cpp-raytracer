#pragma once

#include "raytracing/tracer/include/options/camera_options.h"
#include "raytracing/geometry/include/ray.h"

#include <cmath>

struct Camera {
private:
    CameraOptions camera_options_;
    double half_height_ = 0;
    double half_width_ = 0;
    Vector forward_;
    Vector right_;
    Vector up_;

public:
    Camera(const CameraOptions& camera_options)
        : camera_options_(camera_options),
          half_height_(std::tan(camera_options.fov / 2)),
          half_width_(half_height_ * camera_options.screen_width / camera_options.screen_height) {
        forward_ = camera_options_.look_from - camera_options_.look_to;
        forward_.Normalize();
        right_ = Vector(0, 1, 0).CrossProduct(forward_);
        if (right_.Length() < kEps) {
            right_ = Vector(1, 0, 0);
        }
        right_.Normalize();
        up_ = forward_.CrossProduct(right_);
    }

    Ray GetRay(int x, int y) const;
};
