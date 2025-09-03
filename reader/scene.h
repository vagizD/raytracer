#pragma once

#include "material.h"
#include "vector.h"
#include "object.h"
#include "light.h"

#include <vector>
#include <unordered_map>
#include <string>
#include <fstream>
#include <filesystem>

#include <iostream>

struct Vertex {
    double x, y, z, w;
    Vector ToVector() const {
        return {x / w, y / w, z / w};
    }
};

struct FaceVertex {
    int v_idx = -1;
    int vt_idx = -1;
    int vn_idx = -1;
    bool has_vt = false;
    bool has_vn = false;
};

class Scene {
public:
    Scene(std::vector<Object>& objects, std::vector<SphereObject>& sphere_objects,
          std::vector<Light>& lights, std::unordered_map<std::string, Material>& materials)
        : objects_(std::move(objects)),
          sphere_objects_(std::move(sphere_objects)),
          lights_(std::move(lights)),
          materials_(std::move(materials)) {
    }

    const std::vector<Object>& GetObjects() const {
        return objects_;
    }

    const std::vector<SphereObject>& GetSphereObjects() const {
        return sphere_objects_;
    }

    const std::vector<Light>& GetLights() const {
        return lights_;
    }

    const std::unordered_map<std::string, Material>& GetMaterials() const {
        return materials_;
    }

private:
    std::vector<Object> objects_;
    std::vector<SphereObject> sphere_objects_;
    std::vector<Light> lights_;
    std::unordered_map<std::string, Material> materials_;
};

std::unordered_map<std::string, Material> ReadMaterials(const std::filesystem::path& path);
Scene ReadScene(const std::filesystem::path& path);

// void FillDefault(Material* material) {
//     material->albedo = {1, 0, 0};
//     material->refraction_index = 1.0;
//     material->ambient_color = {0, 0, 0};
//     material->diffuse_color = {0, 0, 0};
//     material->intensity = {0, 0, 0};
//     material->specular_color = {0, 0, 0};
//     material->specular_exponent = 0;
// }

int ProcessFaceIndex(int idx, int n) {
    if (n == 0) {
        return idx;
    }
    if (idx > 0) {
        --idx;
    }
    return (idx + n) % n;
}

double Clip(double x, double a_min = 0.0, double a_max = 1.0) {
    return std::max(std::min(x, a_max), a_min);
}

std::pair<bool, Vector> GetNormal(std::vector<Vector>& normals, const int idx) {
    return idx == -1 ? std::make_pair(false, Vector()) : std::make_pair(true, normals[idx]);
}

// -- Handlers for .mtl -- //
void ParseAmbientColor(Material* material, std::stringstream& line_stream) {
    double r, g, b;
    line_stream >> r >> g >> b;
    material->ambient_color = {r, g, b};
}

void ParseDiffuseColor(Material* material, std::stringstream& line_stream) {
    double r, g, b;
    line_stream >> r >> g >> b;
    material->diffuse_color = {r, g, b};
}

void ParseSpecularColor(Material* material, std::stringstream& line_stream) {
    double r, g, b;
    line_stream >> r >> g >> b;
    material->specular_color = {r, g, b};
}

void ParseIntensity(Material* material, std::stringstream& line_stream) {
    double r, g, b;
    line_stream >> r >> g >> b;
    material->intensity = {r, g, b};
}

void ParseSpecularExponent(Material* material, std::stringstream& line_stream) {
    double e;
    line_stream >> e;
    material->specular_exponent = e;
}

void ParseRefractionIndex(Material* material, std::stringstream& line_stream) {
    double ri;
    line_stream >> ri;
    material->refraction_index = ri;
}

void ParseAlbedo(Material* material, std::stringstream& line_stream) {
    double a, b, c;
    line_stream >> a >> b >> c;
    material->albedo = {a, b, c};
}
// -- Handlers for .mtl -- //

std::unordered_map<std::string, Material> ReadMaterials(const std::filesystem::path& path) {
    std::unordered_map<std::string, Material> materials;
    std::string cur_material_name;
    Material* cur_material = nullptr;

    std::ifstream file_stream(path);
    std::string line, cmd;
    while (std::getline(file_stream, line)) {
        std::stringstream line_stream(line);
        if (!(line_stream >> cmd)) {
            continue;
        }

        if (cmd == "newmtl") {
            if (cur_material) {
                materials[cur_material_name] = *cur_material;
                delete cur_material;
            }
            line_stream >> cur_material_name;
            cur_material = new Material();
            cur_material->name = cur_material_name;
            // FillDefault(cur_material);
        } else if (cmd == "Ka") {
            if (cur_material) {
                ParseAmbientColor(cur_material, line_stream);
            }
        } else if (cmd == "Kd") {
            if (cur_material) {
                ParseDiffuseColor(cur_material, line_stream);
            }
        } else if (cmd == "Ks") {
            if (cur_material) {
                ParseSpecularColor(cur_material, line_stream);
            }
        } else if (cmd == "Ke") {
            if (cur_material) {
                ParseIntensity(cur_material, line_stream);
            }
        } else if (cmd == "Ns") {
            if (cur_material) {
                ParseSpecularExponent(cur_material, line_stream);
            }
        } else if (cmd == "Ni") {
            if (cur_material) {
                ParseRefractionIndex(cur_material, line_stream);
            }
        } else if (cmd == "al") {
            if (cur_material) {
                ParseAlbedo(cur_material, line_stream);
            }
        } else {
            // std::cerr << "UNKNOWN COMMAND: " << cmd << std::endl;
        }
    }
    if (cur_material) {
        materials[cur_material_name] = *cur_material;
        delete cur_material;
    }
    return materials;
}

// -- Handlers for .obj -- //
void ParseVertex(std::vector<Vertex>& vertices, std::stringstream& line_stream) {
    double x, y, z;
    double w = 1.0;
    line_stream >> x >> y >> z;
    line_stream >> w;
    vertices.emplace_back(x, y, z, w);
}

void ParseNormal(std::vector<Vector>& normals, std::stringstream& line_stream) {
    double x, y, z;
    line_stream >> x >> y >> z;
    normals.emplace_back(x, y, z);
}

void ParseFaces(const Material* material, std::vector<Object>& objects,
                const std::vector<Vertex>& vertices, std::vector<Vector>& normals,
                std::stringstream& line_stream) {
    const int n_vertices = static_cast<int>(vertices.size());
    const int n_normals = static_cast<int>(normals.size());
    int cnt = 0;  // keep track of processed vertices

    FaceVertex first_fv, prev_fv;
    std::string token;
    while (line_stream >> token) {
        std::stringstream token_stream(token);

        FaceVertex fv;

        // parse token
        token_stream >> fv.v_idx;
        if (token_stream.peek() == '/') {
            token_stream.ignore();
            if (token_stream.peek() == '/') {  // v//vn
                token_stream.ignore();
                token_stream >> fv.vn_idx;
                fv.has_vn = true;
            } else {  // v/vt/vn
                token_stream >> fv.vt_idx;
                fv.has_vt = true;
                if (token_stream.peek() == '/') {
                    token_stream.ignore();
                    token_stream >> fv.vn_idx;
                    fv.has_vn = true;
                }
            }
        }

        // process C++ indexes
        fv.v_idx = ProcessFaceIndex(fv.v_idx, n_vertices);
        // fv.vt_idx = ProcessFaceIndex(fv.vt_idx, n_textures);
        fv.vn_idx = ProcessFaceIndex(fv.vn_idx, n_normals);

        // cut polygon into triangles
        if (cnt >= 2) {  // add face
            Triangle face_triangle(vertices[first_fv.v_idx].ToVector(),
                                   vertices[prev_fv.v_idx].ToVector(),
                                   vertices[fv.v_idx].ToVector());
            std::array<std::pair<bool, Vector>, 3> face_normals;

            face_normals[0] = GetNormal(normals, first_fv.vn_idx);
            face_normals[1] = GetNormal(normals, prev_fv.vn_idx);
            face_normals[2] = GetNormal(normals, fv.vn_idx);

            objects.emplace_back(material, face_triangle, face_normals);
        }
        if (first_fv.v_idx == -1) {
            first_fv = fv;
        }
        prev_fv = fv;
        ++cnt;
    }
}

void ParseMaterials(std::unordered_map<std::string, Material>& materials,
                    const std::filesystem::path& path, std::stringstream& line_stream) {
    std::filesystem::path base_path = path.parent_path();
    std::filesystem::path filename;
    line_stream >> filename;

    auto new_materials = ReadMaterials(base_path / filename);
    for (auto& new_material : new_materials) {
        if (!materials.contains(new_material.first)) {
            materials[new_material.first] = new_material.second;
        }
    }
    // materials.merge(new_materials);
}

void ParseSphereObject(Material* material, std::vector<SphereObject>& sphere_objects,
                       std::stringstream& line_stream) {
    double x, y, z, r;
    line_stream >> x >> y >> z >> r;
    Sphere sphere({x, y, z}, r);
    sphere_objects.emplace_back(material, sphere);
}

void ParseLight(std::vector<Light>& lights, std::stringstream& line_stream) {
    double x, y, z, r, g, b;
    line_stream >> x >> y >> z >> r >> g >> b;
    Vector position(x, y, z);
    // Vector intensity(r, g, b);
    Vector intensity(Clip(r), Clip(g), Clip(b));
    lights.emplace_back(position, intensity);
}
// -- Handlers for .obj -- //

Scene ReadScene(const std::filesystem::path& path) {
    std::vector<Object> objects;
    std::vector<SphereObject> sphere_objects;
    std::vector<Light> lights;
    std::unordered_map<std::string, Material> materials;

    std::string cur_material_name;
    Material* cur_material = nullptr;
    std::vector<Vertex> vertices;
    std::vector<Vector> normals;

    std::ifstream file_stream(path);
    std::string line, cmd;
    while (std::getline(file_stream, line)) {
        std::stringstream line_stream(line);
        if (!(line_stream >> cmd)) {
            continue;
        }

        if (cmd == "usemtl") {
            line_stream >> cur_material_name;
            cur_material = &materials[cur_material_name];
        } else if (cmd == "v") {
            ParseVertex(vertices, line_stream);
        } else if (cmd == "vn") {
            ParseNormal(normals, line_stream);
        } else if (cmd == "f") {
            ParseFaces(cur_material, objects, vertices, normals, line_stream);
        } else if (cmd == "mtllib") {
            ParseMaterials(materials, path, line_stream);
        } else if (cmd == "S") {
            ParseSphereObject(cur_material, sphere_objects, line_stream);
        } else if (cmd == "P") {
            ParseLight(lights, line_stream);
        } else {
            // std::cerr << "UNKNOWN COMMAND: " << cmd << std::endl;
        }
    }
    return {objects, sphere_objects, lights, materials};
}
