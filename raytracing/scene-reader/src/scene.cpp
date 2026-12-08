#include <raytracing/scene-reader/include/scene.h>
#include <fstream>
#include <sstream>
#include <string>
#include <variant>

const std::vector<Object>& Scene::GetObjects() const {
    return object_;
}
const std::vector<SphereObject>& Scene::GetSphereObjects() const {
    return sphere_object_;
}
const std::vector<Light>& Scene::GetLights() const {
    return lights_;
}
const std::unordered_map<std::string, Material>& Scene::GetMaterials() const {
    return materials_;
}

std::pair<int, int> FReader(std::string str, size_t v_size, size_t n_size) {
    size_t idx1 = str.find('/', 0);
    std::string a;
    std::string b;
    if (idx1 == std::string::npos) {
        return {std::stoi(str) > 0 ? std::stoi(str) - 1 : std::stoi(str) + v_size, -1};
    }
    size_t idx2 = str.find('/', idx1 + 1);
    if (idx2 == std::string::npos) {
        a = str.substr(0, idx1);
        return {std::stoi(a) > 0 ? std::stoi(a) - 1 : std::stoi(a) + v_size, -1};
    }
    a = str.substr(0, idx1);
    b = str.substr(idx2 + 1);

    return {std::stoi(a) > 0 ? std::stoi(a) - 1 : std::stoi(a) + v_size,
            std::stoi(b) > 0 ? std::stoi(b) - 1 : std::stoi(b) + n_size};
}

std::unordered_map<std::string, Material> ReadMaterials(const std::filesystem::path& path) {
    std::ifstream file = std::ifstream(path);
    std::unordered_map<std::string, Material> result;
    std::string current_string;
    std::string current_material_name;
    Material* pmaterial = nullptr;

    while (std::getline(file, current_string)) {

        std::istringstream iss(current_string);
        std::string curr_word;
        iss >> curr_word;

        if (curr_word == "newmtl") {
            iss >> current_material_name;
            Material current_material(current_material_name);
            result[current_material_name] = current_material;
            pmaterial = &result[current_material_name];
        }

        if (curr_word == "Ka") {
            double a, b, c;
            iss >> a >> b >> c;
            if (pmaterial != nullptr) {
                (*pmaterial).ambient_color = Vector(a, b, c);
            }
        }

        if (curr_word == "Kd") {
            double a, b, c;
            iss >> a >> b >> c;
            if (pmaterial != nullptr) {
                (*pmaterial).diffuse_color = Vector(a, b, c);
            }
        }
        if (curr_word == "Ks") {
            double a, b, c;
            iss >> a >> b >> c;
            if (pmaterial != nullptr) {
                (*pmaterial).specular_color = Vector(a, b, c);
            }
        }
        if (curr_word == "Ke") {
            double a, b, c;
            iss >> a >> b >> c;
            if (pmaterial != nullptr) {
                (*pmaterial).intensity = Vector(a, b, c);
            }
        }
        if (curr_word == "Ns") {
            double a;
            iss >> a;
            if (pmaterial != nullptr) {
                (*pmaterial).specular_exponent = a;
            }
        }
        if (curr_word == "Ni") {
            double a;
            iss >> a;
            if (pmaterial != nullptr) {
                (*pmaterial).refraction_index = a;
            }
        }
        if (curr_word == "al") {
            double a, b, c;
            iss >> a >> b >> c;
            if (pmaterial != nullptr) {
                (*pmaterial).albedo = Vector(a, b, c);
            }
        }
    }
    return result;
}

Scene ReadScene(const std::filesystem::path& path) {
    std::ifstream file = std::ifstream(path);
    std::string current_string;
    Scene scene;
    Material* pmaterial = nullptr;

    while (std::getline(file, current_string)) {
        std::istringstream iss(current_string);
        std::string curr_word;
        iss >> curr_word;

        if (curr_word == "v") {
            double a, b, c;
            iss >> a >> b >> c;
            scene.vertices_.push_back(Vector(a, b, c));
        }

        if (curr_word == "vn") {
            double a, b, c;
            iss >> a >> b >> c;
            scene.normals_.push_back(Vector(a, b, c));
        }

        if (curr_word == "S") {
            double a, b, c, radius;
            iss >> a >> b >> c >> radius;
            SphereObject sphere_object;
            Sphere sphere(Vector(a, b, c), radius);
            sphere_object.sphere = sphere;
            sphere_object.material = pmaterial;
            (scene.sphere_object_).push_back(sphere_object);
        }

        if (curr_word == "P") {
            double a, b, c, d, e, f;
            iss >> a >> b >> c >> d >> e >> f;
            Vector vec1(a, b, c);
            Vector vec2(d, e, f);
            Light light;
            light.position = vec1;
            light.intensity = vec2;
            (scene.lights_).push_back(light);
        }
        if (curr_word == "usemtl") {
            std::string mtl;
            iss >> mtl;
            pmaterial = &scene.materials_.at(mtl);
        }
        if (curr_word == "mtllib") {
            std::string mtl_name;
            iss >> mtl_name;
            std::filesystem::path mtl_path = path.parent_path() / mtl_name;
            scene.materials_ = ReadMaterials(mtl_path);
        }
        if (curr_word == "f") {
            std::vector<Vector> vertices;
            std::vector<const Vector*> normals;
            std::string curr;
            while (iss >> curr) {
                auto [a, b] = FReader(curr, scene.vertices_.size(), scene.normals_.size());
                vertices.push_back(scene.vertices_[a]);
                if (b == -1) {
                    normals.push_back(nullptr);
                } else {
                    normals.push_back(&scene.normals_[b]);
                }
            }
            for (size_t idx = 1; idx + 1 < vertices.size(); idx++) {
                Object trian;
                trian.material = pmaterial;
                trian.polygon = Triangle(vertices[0], vertices[idx], vertices[idx + 1]);
                trian.normals = {normals[0], normals[idx], normals[idx + 1]};
                scene.object_.push_back(trian);
            }
        }
    }
    return scene;
}
