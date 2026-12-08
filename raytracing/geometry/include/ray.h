#pragma once

#include "vector.h"

struct Ray {
private:
    Vector origin_{};
    Vector direction_{};

public:
    Ray() = default;

    Ray(Vector origin, Vector direction) {
        direction.Normalize();
        origin_ = origin;
        direction_ = direction;
    }

    const Vector &GetOrigin() const {
        return origin_;
    }

    const Vector &GetDirection() const {
        return direction_;
    }

    Vector operator[](double t) const {
        return origin_ + direction_ * t;
    }
};
