#pragma once

#include <array>
#include <cmath>

constexpr auto kEps = 1e-9;

struct Vector {
private:
    std::array<double, 3> data_{};

public:
    Vector(double x1, double x2, double x3) : data_{x1, x2, x3} {
    }
    Vector() = default;

    double GetX() const {
        return data_[0];
    }
    double GetY() const {
        return data_[1];
    }
    double GetZ() const {
        return data_[2];
    }

    double DotProduct(const Vector &other) const {
        return other.GetX() * GetX() + other.GetY() * GetY() + other.GetZ() * GetZ();
    }

    Vector CrossProduct(const Vector &other) const {
        Vector result;
        result.data_[0] = GetY() * other.GetZ() - GetZ() * other.GetY();
        result.data_[1] = GetZ() * other.GetX() - GetX() * other.GetZ();
        result.data_[2] = GetX() * other.GetY() - GetY() * other.GetX();
        return result;
    }

    Vector ElementMultiply(const Vector &other) const {
        Vector result;
        result.data_[0] = GetX() * other.GetX();
        result.data_[1] = GetY() * other.GetY();
        result.data_[2] = GetZ() * other.GetZ();
        return result;
    }

    double Length() const {
        return std::sqrt(GetX() * GetX() + GetY() * GetY() + GetZ() * GetZ());
    }

    void Normalize() {
        if (GetX() == 0 && GetY() == 0 && GetZ() == 0) {
            return;
        }
        double len = Length();
        data_[0] /= len;
        data_[1] /= len;
        data_[2] /= len;
    }

    Vector operator-(const Vector &other) const {
        Vector result;
        result.data_[0] = GetX() - other.GetX();
        result.data_[1] = GetY() - other.GetY();
        result.data_[2] = GetZ() - other.GetZ();
        return result;
    }

    Vector operator+(const Vector &other) const {
        Vector result;
        result.data_[0] = GetX() + other.GetX();
        result.data_[1] = GetY() + other.GetY();
        result.data_[2] = GetZ() + other.GetZ();
        return result;
    }

    Vector operator*(const double other) const {
        Vector result;
        result.data_[0] = GetX() * other;
        result.data_[1] = GetY() * other;
        result.data_[2] = GetZ() * other;
        return result;
    }

    Vector operator/(const double other) const {
        Vector result;
        result.data_[0] = GetX() / other;
        result.data_[1] = GetY() / other;
        result.data_[2] = GetZ() / other;
        return result;
    }

    double &operator[](size_t i) {
        return data_[i];
    }
    double operator[](size_t i) const {
        return data_[i];
    }
};

inline double Length(const Vector &v) {
    return v.Length();
}
inline double DotProduct(const Vector &a, const Vector &b) {
    return a.DotProduct(b);
}
inline Vector CrossProduct(const Vector &a, const Vector &b) {
    return a.CrossProduct(b);
}
