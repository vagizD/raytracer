#pragma once

#include "vector.h"
#include "sphere.h"
#include "intersection.h"
#include "triangle.h"
#include "ray.h"
#include "quadratic.h"

#include <optional>

std::optional<Intersection> GetIntersection(const Ray& ray, const Sphere& sphere);
std::optional<Intersection> GetIntersection(const Ray& ray, const Triangle& triangle);

Vector Reflect(const Vector& ray, const Vector& normal);
std::optional<Vector> Refract(const Vector& ray, const Vector& normal, double eta);
Vector GetBarycentricCoords(const Triangle& triangle, const Vector& point);

std::optional<Intersection> GetIntersection(const Ray& ray, const Sphere& sphere) {
    const auto dir = ray.GetDirection();
    const auto origin = ray.GetOrigin();
    const auto center = sphere.GetCenter();
    const double radius = sphere.GetRadius();

    const auto origin_centered = origin - center;

    const double a = 1;  // normalized ray direction
    const double b = 2 * DotProduct(dir, origin_centered);
    const double c = DotProduct(origin_centered, origin_centered) - radius * radius;

    const auto [count, first, second] = SolveQuadratic(a, b, c);

    double t;  // closest intersection with sphere to ray origin

    switch (count) {
        case RootCount::kOne:  // implies ray touches the sphere
            t = first;
            break;
        case RootCount::kTwo:  // implies ray has two intersections
            t = first;
            if (t < 0 && second > 0) {  // ray origin inside the sphere
                t = second;
            }
            break;
        default:
            return {};
    }

    if (t > 0) {
        const auto prolongation = t * dir;
        const Vector position = origin + prolongation;
        Vector normal = position - center;
        if (DotProduct(normal, dir) > 0) {
            normal = -1 * normal;
        }
        const double distance = Length(prolongation);
        return Intersection{position, normal, distance};
    }
    return {};
}

std::optional<Intersection> GetIntersection(const Ray& ray, const Triangle& triangle) {
    constexpr float kEpsilon = std::numeric_limits<float>::epsilon();

    const auto dir = ray.GetDirection();
    const auto origin = ray.GetOrigin();
    const auto e1 = triangle[1] - triangle[0];
    const auto e2 = triangle[2] - triangle[0];

    // Cramer's Rule
    const auto cross_d_e2 = CrossProduct(dir, e2);
    const double det = DotProduct(e1, cross_d_e2);  // system determinant

    // ray parallel to the plane of triangle ~ linear dependence
    if (-kEpsilon < det && det < kEpsilon) {
        return std::nullopt;
    }

    const double inv_det = 1.0 / det;

    const auto y = origin - triangle[0];
    const double u = inv_det * DotProduct(y, cross_d_e2);

    // not barycentric coordinate
    if ((u < 0 && -u > kEpsilon) || (u > 1 && u - 1 > kEpsilon)) {
        return std::nullopt;
    }

    const auto cross_y_e1 = CrossProduct(y, e1);
    const double w = inv_det * DotProduct(dir, cross_y_e1);

    // not barycentric coordinate
    if ((w < 0 && -w > kEpsilon) || (u + w > 1 && u + w - 1 > kEpsilon)) {
        return std::nullopt;
    }

    // compute t
    const double t = inv_det * DotProduct(e2, cross_y_e1);
    if (t > kEpsilon) {  // consider ray direction
        const auto prolongation = t * dir;
        const Vector position = origin + prolongation;
        Vector normal = CrossProduct(e1, e2);
        if (DotProduct(normal, dir) > 0) {
            normal = -1 * normal;
        }
        const double distance = Length(prolongation);
        return Intersection{position, normal, distance};
    }
    return std::nullopt;
}

Vector Reflect(const Vector& ray, const Vector& normal) {
    // cosine of incidence angle
    const double c = -DotProduct(ray, normal);
    return ray + (2 * c) * normal;
}

std::optional<Vector> Refract(const Vector& ray, const Vector& normal, double eta) {
    // cosine of incidence angle
    const double c1 = -DotProduct(ray, normal);
    // cosine of refracted angle
    const double s2_sq = eta * eta * (1 - c1 * c1);
    if (s2_sq > 1) {
        return {};
    }
    const double c2 = std::sqrt(1 - s2_sq);
    return eta * ray + (eta * c1 - c2) * normal;
}

// Sometimes projection plane is degenerate, this is why we need to consider three planes
// Vector GetBarycentricCoords(const Triangle& triangle, const Vector& point) {
//     Vector y = point - triangle[0];
//     Vector e1 = triangle[1] - triangle[0];
//     Vector e2 = triangle[2] - triangle[0];
//
//     // Cramer's Rule with only two components
//     const double det = e1[0] * e2[1] - e1[1] * e2[0];
//     const double inv_det = 1.0 / det;
//
//     const double u = inv_det * (y[0] * e2[1] - y[1] * e2[0]);
//     const double w = inv_det * (e1[0] * y[1] - e1[1] * y[0]);
//     const double v = 1.0 - u - w;
//     return {v, u, w};
// }

Vector GetBarycentricCoords(const Triangle& triangle, const Vector& point) {
    // Triangle vertices
    Vector v0 = triangle[0];
    Vector v1 = triangle[1];
    Vector v2 = triangle[2];

    // Vectors from v0 to point and edges
    Vector y = point - v0;
    Vector e1 = v1 - v0;
    Vector e2 = v2 - v0;

    // Compute triangle normal to choose projection plane
    Vector normal = CrossProduct(e1, e2);
    double nx = std::abs(normal[0]);
    double ny = std::abs(normal[1]);
    double nz = std::abs(normal[2]);

    // Select projection plane with the largest normal component (max area)
    double u, v;
    double det, inv_det;
    const Vector midpoint(1. / 3., 1. / 3., 1. / 3.);

    if (nx >= ny && nx >= nz) {
        // YZ plane
        det = e1[1] * e2[2] - e1[2] * e2[1];  // e1.y * e2.z - e1.z * e2.y
        if (std::abs(det) < 1e-10) {
            return midpoint;
        }
        inv_det = 1.0 / det;
        u = inv_det * (y[1] * e2[2] - y[2] * e2[1]);  // y.y * e2.z - y.z * e2.y
        v = inv_det * (e1[1] * y[2] - e1[2] * y[1]);  // e1.y * y.z - e1.z * y.y
    } else if (ny >= nx && ny >= nz) {
        // XZ plane (ignore Y)
        det = e1[0] * e2[2] - e1[2] * e2[0];  // e1.x * e2.z - e1.z * e2.x
        if (std::abs(det) < 1e-10) {
            return midpoint;
        }
        inv_det = 1.0 / det;
        u = inv_det * (y[0] * e2[2] - y[2] * e2[0]);  // y.x * e2.z - y.z * e2.x
        v = inv_det * (e1[0] * y[2] - e1[2] * y[0]);  // e1.x * y.z - e1.z * y.x
    } else {
        // XY plane (ignore Z)
        det = e1[0] * e2[1] - e1[1] * e2[0];  // e1.x * e2.y - e1.y * e2.x
        if (std::abs(det) < 1e-10) {
            return midpoint;
        }
        inv_det = 1.0 / det;
        u = inv_det * (y[0] * e2[1] - y[1] * e2[0]);  // y.x * e2.y - y.y * e2.x
        v = inv_det * (e1[0] * y[1] - e1[1] * y[0]);  // e1.x * y.y - e1.y * y.x
    }

    double w = 1.0 - u - v;
    return {w, u, v};
}
