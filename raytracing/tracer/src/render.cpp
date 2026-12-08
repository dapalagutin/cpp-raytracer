#include <raytracing/tracer/include/render.h>
#include <raytracing/geometry/include/geometry.h>
#include <raytracing/tracer/include/camera.h>
#include <raytracing/scene-reader/include/scene.h>

#include <cmath>
#include <cstddef>
#include <optional>
#include <limits>
#include <utility>
#include "raytracing/geometry/include/intersection.h"
#include "raytracing/geometry/include/sphere.h"
#include "raytracing/geometry/include/vector.h"
#include "raytracing/scene-reader/include/object.h"
#include "raytracing/tracer/include/options/camera_options.h"
#include "raytracing/tracer/include/options/render_options.h"
#include <vector>
#include <algorithm>

std::pair<std::optional<Intersection>, const Object*> GetIntersectionWithScene(const Ray& ray,
                                                                               const Scene& scene) {

    double nearest_dist = std::numeric_limits<double>::max();
    std::optional<Intersection> nearest_int = std::nullopt;
    const Object* pobj = nullptr;

    for (const auto& obj : scene.GetObjects()) {
        std::optional<Intersection> intersetion = GetIntersection(ray, obj.polygon);
        if (intersetion != std::nullopt) {
            double curr_dist = intersetion->GetDistance();
            if (curr_dist < nearest_dist) {
                nearest_dist = curr_dist;
                nearest_int = intersetion;
                pobj = &obj;
            }
        }
    }

    for (const auto& obj : scene.GetSphereObjects()) {
        std::optional<Intersection> intersetion = GetIntersection(ray, obj.sphere);
        if (intersetion != std::nullopt) {
            double curr_dist = intersetion->GetDistance();
            if (curr_dist < nearest_dist) {
                nearest_dist = curr_dist;
                nearest_int = intersetion;
                pobj = nullptr;
            }
        }
    }
    return {nearest_int, pobj};
}

void RenderDepth(const Scene& scene, const CameraOptions& camera_options, Image& image) {

    Camera camera(camera_options);
    int height = camera_options.screen_height;
    int width = camera_options.screen_width;
    std::vector<double> distances(height * width, -1);
    double max_dist = -1;

    for (int x = 0; x < width; x++) {
        for (int y = 0; y < height; y++) {
            Ray curr_ray = camera.GetRay(x, y);
            std::optional<Intersection> curr_inter =
                GetIntersectionWithScene(curr_ray, scene).first;
            if (curr_inter != std::nullopt) {
                if (curr_inter->GetDistance() > max_dist) {
                    max_dist = curr_inter->GetDistance();
                }
                distances[y * width + x] = curr_inter->GetDistance();
            }
        }
    }

    for (int x = 0; x < width; x++) {
        for (int y = 0; y < height; y++) {
            RGB colour;
            double d = distances[y * width + x];
            if (d == -1) {
                colour = {255, 255, 255};
            } else {
                int c = static_cast<int>(d / max_dist * 255);
                colour = {c, c, c};
            }
            image.SetPixel(colour, y, x);
        }
    }
}

void RenderNormal(const Scene& scene, const CameraOptions& camera_options, Image& image) {

    Camera camera(camera_options);
    int height = camera_options.screen_height;
    int width = camera_options.screen_width;

    for (int x = 0; x < width; x++) {
        for (int y = 0; y < height; y++) {
            Ray curr_ray = camera.GetRay(x, y);
            std::pair<std::optional<Intersection>, const Object*> curr_inter =
                GetIntersectionWithScene(curr_ray, scene);
            RGB colour;
            if (curr_inter.first == std::nullopt) {
                colour = {0, 0, 0};
            } else {
                Vector n = curr_inter.first->GetNormal();
                if (curr_inter.second != nullptr && (*curr_inter.second).GetNormal(0) != nullptr) {
                    Vector weights = GetBarycentricCoords((*curr_inter.second).polygon,
                                                          curr_inter.first->GetPosition());

                    Vector v0 = *(curr_inter.second->GetNormal(0));
                    Vector v1 = *(curr_inter.second->GetNormal(1));
                    Vector v2 = *(curr_inter.second->GetNormal(2));
                    n = v0 * weights[0] + v1 * weights[1] + v2 * weights[2];
                    n.Normalize();
                    if (n.DotProduct(curr_ray.GetDirection()) > 0) {
                        n = n * (-1);
                    }
                }
                int c1 = static_cast<int>((n[0] / 2 + 0.5) * 255);
                int c2 = static_cast<int>((n[1] / 2 + 0.5) * 255);
                int c3 = static_cast<int>((n[2] / 2 + 0.5) * 255);
                colour = {c1, c2, c3};
            }
            image.SetPixel(colour, y, x);
        }
    }
}

struct InterInfo {
private:
    std::optional<Intersection> intersection_;
    const Material* material_ = nullptr;
    const Object* object_ = nullptr;

public:
    bool inside;
    InterInfo(std::optional<Intersection> intersection, const Material* material,
              const Object* object, bool inside)
        : intersection_(intersection), material_(material), object_(object), inside(inside) {
    }

    const Material* GetMaterial() const {
        return material_;
    }
    const Object* GetObject() const {
        return object_;
    }
    std::optional<Intersection> GetIntersection() const {
        return intersection_;
    }
};

std::optional<InterInfo> GetFullIntersection(const Ray& ray, const Scene& scene) {
    double nearest_dist = std::numeric_limits<double>::max();
    std::optional<Intersection> nearest_int = std::nullopt;
    const Object* pobj = nullptr;
    const Material* pmaterial = nullptr;
    const SphereObject* psphere = nullptr;

    for (const auto& obj : scene.GetObjects()) {
        std::optional<Intersection> intersetion = GetIntersection(ray, obj.polygon);
        if (intersetion != std::nullopt) {
            double curr_dist = intersetion->GetDistance();
            if (curr_dist < nearest_dist) {
                nearest_dist = curr_dist;
                nearest_int = intersetion;
                pobj = &obj;
                pmaterial = obj.material;
            }
        }
    }

    for (const auto& obj : scene.GetSphereObjects()) {
        std::optional<Intersection> intersetion = GetIntersection(ray, obj.sphere);
        if (intersetion != std::nullopt) {
            double curr_dist = intersetion->GetDistance();
            if (curr_dist < nearest_dist) {
                nearest_dist = curr_dist;
                nearest_int = intersetion;
                pobj = nullptr;
                pmaterial = obj.material;
                psphere = &obj;
            }
        }
    }
    if (nearest_int == std::nullopt) {
        return std::nullopt;
    }
    bool inside;
    if (psphere != nullptr) {
        inside =
            (psphere->sphere.GetCenter() - ray.GetOrigin()).Length() < psphere->sphere.GetRadius();
    } else {
        inside = false;
    }
    return InterInfo(nearest_int, pmaterial, pobj, inside);
}

Vector TraceRay(const Ray& ray, const Scene& scene, int depth) {
    std::optional<InterInfo> inter_info = GetFullIntersection(ray, scene);
    if (inter_info == std::nullopt) {
        return Vector(0, 0, 0);
    }

    Vector illumination(0, 0, 0);
    Vector normal = inter_info->GetIntersection()->GetNormal();
    Vector v = ray.GetOrigin() - inter_info->GetIntersection()->GetPosition();
    v.Normalize();

    if (inter_info->GetObject() != nullptr && inter_info->GetObject()->GetNormal(0) != nullptr) {
        Vector weights = GetBarycentricCoords(inter_info->GetObject()->polygon,
                                              inter_info->GetIntersection()->GetPosition());

        Vector n0 = *(inter_info->GetObject()->GetNormal(0));
        Vector n1 = *(inter_info->GetObject()->GetNormal(1));
        Vector n2 = *(inter_info->GetObject()->GetNormal(2));
        normal = n0 * weights[0] + n1 * weights[1] + n2 * weights[2];
    }
    normal.Normalize();
    if (normal.DotProduct(ray.GetDirection()) > 0) {
        normal = normal * (-1);
    }

    Vector refl_illum;
    double al1 = inter_info->GetMaterial()->albedo[1];
    Vector d = ray.GetDirection();
    if (al1 != 0 && depth > 0 &&
        (!inter_info->inside || inter_info->GetMaterial()->albedo[2] == 0)) {
        Vector reflect = d - normal * 2 * d.DotProduct(normal);
        reflect.Normalize();
        Ray ray_reflect(inter_info->GetIntersection()->GetPosition() + reflect * kEps, reflect);
        refl_illum = TraceRay(ray_reflect, scene, depth - 1);
    }

    Vector refr_illum;
    double al2 = inter_info->GetMaterial()->albedo[2];
    double ni = inter_info->GetMaterial()->refraction_index;
    bool inside = inter_info->inside;
    double etta = inside ? ni : 1 / ni;
    double weight = inside ? 1 : al2;
    std::optional<Vector> refr = Refract(ray.GetDirection(), normal, etta);

    if (al2 != 0 && depth > 0 && refr != std::nullopt) {
        Ray ray_refract(inter_info->GetIntersection()->GetPosition() - normal * kEps, *refr);
        refr_illum = TraceRay(ray_refract, scene, depth - 1);
    }

    for (const auto& light : scene.GetLights()) {
        Vector intensity = light.intensity;
        Vector l = light.position - inter_info->GetIntersection()->GetPosition();
        l.Normalize();
        if (normal.DotProduct(l) <= 0) {
            continue;
        }

        Ray ray(inter_info->GetIntersection()->GetPosition() + l * kEps, l);
        std::optional<InterInfo> inter = GetFullIntersection(ray, scene);

        if (inter == std::nullopt ||
            (inter->GetIntersection()->GetDistance()) >
                (light.position - inter_info->GetIntersection()->GetPosition()).Length()) {
            Vector diffusion = intensity * std::max(static_cast<double>(0), l.DotProduct(normal));
            Vector r = normal * 2 * DotProduct(normal, l) - l;
            Vector specular =
                intensity * std::pow(std::max(static_cast<double>(0), r.DotProduct(v)),
                                     inter_info->GetMaterial()->specular_exponent);
            illumination = illumination +
                           diffusion.ElementMultiply(inter_info->GetMaterial()->diffuse_color) +
                           specular.ElementMultiply(inter_info->GetMaterial()->specular_color);
        } else {
            continue;
        }
    }

    illumination = illumination * inter_info->GetMaterial()->albedo[0] +
                   inter_info->GetMaterial()->ambient_color + inter_info->GetMaterial()->intensity +
                   refl_illum * al1 + refr_illum * weight;

    return illumination;
}

Vector ToneMapping(Vector v_in, double max_value) {
    Vector v_out;
    if (max_value != 0) {
        for (int ind = 0; ind < 3; ind++) {
            v_out[ind] = std::pow(
                v_in[ind] * (1 + v_in[ind] / (max_value * max_value)) / (1 + v_in[ind]), 1 / 2.2);
        }
        return v_out;
    }
    return v_in;
}

void RenderFull(const Scene& scene, const CameraOptions& camera_options, Image& image,
                const RenderOptions& render_oprions) {
    Camera camera(camera_options);
    int depth = render_oprions.depth;
    int height = camera_options.screen_height;
    int width = camera_options.screen_width;
    std::vector<Vector> result;
    double max_value = 0;
    for (int x = 0; x < width; x++) {
        for (int y = 0; y < height; y++) {
            Ray curr_ray = camera.GetRay(x, y);
            Vector illumination = TraceRay(curr_ray, scene, depth);
            result.push_back(illumination);
            max_value = std::max({max_value, illumination[0], illumination[1], illumination[2]});
        }
    }
    for (int x = 0; x < width; x++) {
        for (int y = 0; y < height; y++) {
            Vector vector = result[x * height + y];
            vector = ToneMapping(vector, max_value);
            RGB colour = {static_cast<int>(vector[0] * 255), static_cast<int>(vector[1] * 255),
                          static_cast<int>(vector[2] * 255)};
            image.SetPixel(colour, y, x);
        }
    }
}

// What do we do when the lights go down?
Image Render(const std::filesystem::path& path, const CameraOptions& camera_options,
             const RenderOptions& render_options) {

    Scene scene = ReadScene(path);
    Image image(camera_options.screen_width, camera_options.screen_height);

    if (render_options.mode == RenderMode::kDepth) {
        RenderDepth(scene, camera_options, image);
    }
    if (render_options.mode == RenderMode::kNormal) {
        RenderNormal(scene, camera_options, image);
    }
    if (render_options.mode == RenderMode::kFull) {
        RenderFull(scene, camera_options, image, render_options);
    }

    return image;
}
