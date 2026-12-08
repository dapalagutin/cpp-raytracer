#pragma once

#include <raytracing/scene-reader/include/light.h>
#include <raytracing/scene-reader/include/material.h>
#include <raytracing/scene-reader/include/object.h>

#include <filesystem>
#include <string>
#include <unordered_map>
#include <vector>
#include <deque>

class Scene {
private:
    std::vector<Object> object_;
    std::vector<SphereObject> sphere_object_;
    std::vector<Light> lights_;
    std::unordered_map<std::string, Material> materials_;
    std::vector<Vector> vertices_;
    std::deque<Vector> normals_;
    friend Scene ReadScene(const std::filesystem::path& path);

public:
    const std::vector<Object>& GetObjects() const;
    const std::vector<SphereObject>& GetSphereObjects() const;
    const std::vector<Light>& GetLights() const;
    const std::unordered_map<std::string, Material>& GetMaterials() const;
};

std::unordered_map<std::string, Material> ReadMaterials(const std::filesystem::path& path);
Scene ReadScene(const std::filesystem::path& path);
