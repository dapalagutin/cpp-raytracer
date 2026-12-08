#pragma once

#include "intersection.h"
#include "ray.h"
#include "sphere.h"
#include "triangle.h"
#include "vector.h"
#include <cmath>
#include <optional>

constexpr double kError = 1e-12;

inline std::optional<Intersection> GetIntersection(const Ray &ray, const Sphere &sphere) {
    Vector origin = ray.GetOrigin();
    Vector direction = ray.GetDirection();
    Vector center = sphere.GetCenter();
    double radius = sphere.GetRadius();

    Vector intersection;
    Vector normal;
    double distance;

    double ox = origin.GetX(), oy = origin.GetY(), oz = origin.GetZ();
    double dx = direction.GetX(), dy = direction.GetY(), dz = direction.GetZ();
    double cx = center.GetX(), cy = center.GetY(), cz = center.GetZ();

    double a = dx * dx + dy * dy + dz * dz;
    double b = 2 * ((ox - cx) * dx + (oy - cy) * dy + (oz - cz) * dz);
    double c =
        (ox - cx) * (ox - cx) + (oy - cy) * (oy - cy) + (oz - cz) * (oz - cz) - radius * radius;

    double discriminant = b * b - 4 * a * c;
    if (discriminant < 0) {
        return std::nullopt;
    }

    double sq = std::sqrt(discriminant);
    double t0 = (-b - sq) / (2 * a);
    double t1 = (-b + sq) / (2 * a);

    if (t0 >= kEps) {
        intersection = ray[t0];
        distance = t0;
    } else if (t1 >= kEps) {
        intersection = ray[t1];
        distance = t1;
    } else {
        return std::nullopt;
    }

    normal = (intersection - center) / radius;
    if (normal.DotProduct(direction) > 0) {
        normal = normal * (-1);
    }
    return Intersection(intersection, normal, distance);
}

inline std::optional<Intersection> GetIntersection(const Ray &ray, const Triangle &triangle) {
    Vector a = triangle.GetVec1();
    Vector b = triangle.GetVec2();
    Vector c = triangle.GetVec3();
    Vector d = ray.GetDirection();
    Vector o = ray.GetOrigin();
    Vector e1 = b - a;
    Vector e2 = c - a;
    Vector p = d.CrossProduct(e2);
    double det = e1.DotProduct(p);

    Vector intersection;
    Vector normal;
    double distance;

    if (std::fabs(det) < kError) {
        return std::nullopt;
    }

    Vector s = o - a;
    double u = s.DotProduct(p) / det;

    if (u < -kError || u > 1 + kError) {
        return std::nullopt;
    }

    Vector q = s.CrossProduct(e1);
    double v = d.DotProduct(q) / det;

    if (v < -kError || u + v > 1 + kError) {
        return std::nullopt;
    }

    double t = e2.DotProduct(q) / det;

    if (t < kEps) {
        return std::nullopt;
    }

    intersection = ray[t];

    normal = e1.CrossProduct(e2);
    normal.Normalize();
    if (normal.DotProduct(d) > 0) {
        normal = normal * (-1);
    }

    distance = t;

    return Intersection(intersection, normal, distance);
}

inline Vector Reflect(const Vector &direction, const Vector &normal) {
    double dot = normal.DotProduct(direction);
    return direction - normal * 2 * dot;
}

inline std::optional<Vector> Refract(const Vector &direction, const Vector &normal, double etta) {
    double dot = normal.DotProduct(direction);
    double k = 1 - etta * etta * (1 - dot * dot);
    if (k < 0) {
        return std::nullopt;
    }
    return direction * etta - normal * (etta * dot + std::sqrt(k));
}

inline Vector GetBarycentricCoords(const Triangle &triangle, const Vector &p) {
    Vector a = triangle.GetVec1();
    Vector b = triangle.GetVec2();
    Vector c = triangle.GetVec3();
    double s = triangle.Area();

    double s0 = 0.5 * ((b - p).CrossProduct(c - p)).Length();
    double s1 = 0.5 * ((c - p).CrossProduct(a - p)).Length();
    double s2 = 0.5 * ((a - p).CrossProduct(b - p)).Length();
    double w0 = s0 / s;
    double w1 = s1 / s;
    double w2 = s2 / s;

    return Vector(w0, w1, w2);
}
