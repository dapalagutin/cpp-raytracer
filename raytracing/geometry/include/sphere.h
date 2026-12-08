#pragma once

#include "vector.h"

struct Sphere {
private:
    Vector center_{};
    double radius_{};

public:
    Sphere() = default;
    Sphere(const Vector &center, double radius) : center_(center), radius_(radius) {
    }
    const Vector &GetCenter() const {
        return center_;
    }
    double GetRadius() const {
        return radius_;
    }
};
