#pragma once

#include "vector.h"
#include <array>

struct Triangle {
private:
    std::array<Vector, 3> data_{};

public:
    Triangle() = default;
    Triangle(const Vector &vec1, const Vector &vec2, const Vector &vec3) : data_{vec1, vec2, vec3} {
    }

    const Vector &GetVec1() const {
        return data_[0];
    }
    const Vector &GetVec2() const {
        return data_[1];
    }
    const Vector &GetVec3() const {
        return data_[2];
    }

    double Area() const {
        Vector ab = data_[1] - data_[0];
        Vector ac = data_[2] - data_[0];
        return 0.5 * (ab.CrossProduct(ac)).Length();
    }

    const Vector &operator[](size_t at) const {
        return data_[at];
    }
};
