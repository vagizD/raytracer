#pragma once

#include "triangle.h"
#include "material.h"
#include "sphere.h"
#include "vector.h"
#include "geometry.h"

struct Object {
    const Material* material = nullptr;
    Triangle polygon;
    std::array<std::pair<bool, Vector>, 3> normals;

    const Vector* GetNormal(size_t index) const {
        return normals[index].first ? &normals[index].second : nullptr;
    }

    Vector GetNormal(const Vector& point) const {
        Vector coords = GetBarycentricCoords(polygon, point);
        return coords[0] * normals[0].second + coords[1] * normals[1].second +
               coords[2] * normals[2].second;
    }

    bool operator==(const Object& other) const {
        if (material != other.material) {
            return false;
        }
        if (polygon[0] != other.polygon[0]) {
            return false;
        }
        if (polygon[1] != other.polygon[1]) {
            return false;
        }
        if (polygon[2] != other.polygon[2]) {
            return false;
        }
        return true;
    }
};

struct SphereObject {
    const Material* material = nullptr;
    Sphere sphere;

    bool operator==(const SphereObject& other) const {
        if (material != other.material) {
            return false;
        }
        if (sphere.GetRadius() != other.sphere.GetRadius()) {
            return false;
        }
        if (sphere.GetCenter() != other.sphere.GetCenter()) {
            return false;
        }
        return true;
    }
};
