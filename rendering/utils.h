#pragma once

#include "../geometry/geometry.h"
#include "../geometry/intersection.h"
#include "../geometry/vector.h"
#include "../geometry/ray.h"
#include "../reader/scene.h"
#include "../reader/object.h"
#include "options/render_options.h"
#include "image_float.h"
#include "limits"

#include <cmath>

std::pair<std::optional<Intersection>, const Object*> FindClosestObject(
    const Scene& scene, const Ray& ray, const Object* ignore_object);
std::pair<std::optional<Intersection>, const SphereObject*> FindClosestSphereObject(
    const Scene& scene, const Ray& ray, const SphereObject* ignore_sphere_object);
Vector ChooseNormal(const Object* object_ptr,
                    const std::optional<Intersection>& triangle_intersection);
bool IsVisible(const Scene& scene, const Vector& position, const Light& light);
RGBFloat TraceRay(const Scene& scene, const Ray& pixel_ray, const RenderOptions& render_options,
                  int depth, bool inside);
std::pair<std::optional<Intersection>, const Object*> FindClosestObject(
    const Scene& scene, const Ray& ray, const Object* ignore_object = nullptr) {
    double min_dist = std::numeric_limits<double>::max();
    const Object* closest_object_ptr = nullptr;
    std::optional<Intersection> closest_intersection = std::nullopt;
    for (auto& object : scene.GetObjects()) {
        if (ignore_object && &object == ignore_object) {
            continue;
        }
        if (const auto intersection = GetIntersection(ray, object.polygon);
            intersection && intersection->GetDistance() < min_dist) {
            closest_object_ptr = &object;
            min_dist = intersection->GetDistance();
            closest_intersection = intersection;
        }
    }
    return {closest_intersection, closest_object_ptr};
}

std::pair<std::optional<Intersection>, const SphereObject*> FindClosestSphereObject(
    const Scene& scene, const Ray& ray, const SphereObject* ignore_sphere_object = nullptr) {
    double min_dist = std::numeric_limits<double>::max();
    const SphereObject* closest_sphere_object = nullptr;
    std::optional<Intersection> closest_intersection = std::nullopt;
    for (auto& sphere_object : scene.GetSphereObjects()) {
        if (ignore_sphere_object && &sphere_object == ignore_sphere_object) {
            continue;
        }
        if (const auto intersection = GetIntersection(ray, sphere_object.sphere);
            intersection && intersection->GetDistance() < min_dist) {
            closest_sphere_object = &sphere_object;
            min_dist = intersection->GetDistance();
            closest_intersection = intersection;
        }
    }
    return {closest_intersection, closest_sphere_object};
}

Vector ChooseNormal(const Object* object_ptr,
                    const std::optional<Intersection>& triangle_intersection) {
    for (size_t i = 0; i < 3; ++i) {
        if (!object_ptr->normals[i].first) {
            return triangle_intersection->GetNormal();
        }
    }
    return object_ptr->GetNormal(triangle_intersection->GetPosition());
}

bool IsVisible(const Scene& scene, const Vector& position, const Light& light,
               const Object* ignore_object, const SphereObject* ignore_sphere_object) {
    Vector l = light.position - position;
    const double dist = Length(l);
    l.Normalize();
    const Ray shadow_ray(position + 1e-4 * l, l);
    auto [triangle_intersection, object_ptr] = FindClosestObject(scene, shadow_ray, ignore_object);
    auto [sphere_intersection, sphere_object_ptr] =
        FindClosestSphereObject(scene, shadow_ray, ignore_sphere_object);

    if (triangle_intersection && triangle_intersection->GetDistance() < dist) {
        return false;
    }
    if (sphere_intersection && sphere_intersection->GetDistance() < dist) {
        return false;
    }
    return true;
}

RGBFloat TraceRay(const Scene& scene, const Ray& pixel_ray, const RenderOptions& render_options,
                  const int depth = 0, const bool inside = false) {
    auto [triangle_intersection, object_ptr] = FindClosestObject(scene, pixel_ray);
    auto [sphere_intersection, sphere_object_ptr] = FindClosestSphereObject(scene, pixel_ray);

    if (render_options.mode == RenderMode::kDepth) {
        double d;
        if (!triangle_intersection && !sphere_intersection) {
            d = 1.0;
        } else if (!triangle_intersection) {
            d = sphere_intersection->GetDistance();
        } else if (!sphere_intersection) {
            d = triangle_intersection->GetDistance();
        } else {
            const auto d_triangle = triangle_intersection->GetDistance();
            const auto d_sphere = sphere_intersection->GetDistance();
            d = std::min(d_triangle, d_sphere);
        }
        return {d, d, d, triangle_intersection or sphere_intersection};
    }

    if (render_options.mode == RenderMode::kNormal) {
        Vector n;
        if (!triangle_intersection && !sphere_intersection) {
            n = {0, 0, 0};
        } else if (!triangle_intersection) {
            n = sphere_intersection->GetNormal();
        } else if (!sphere_intersection) {
            n = ChooseNormal(object_ptr, triangle_intersection);
        } else {
            if (triangle_intersection->GetDistance() < sphere_intersection->GetDistance()) {
                n = ChooseNormal(object_ptr, triangle_intersection);
            } else {
                n = sphere_intersection->GetNormal();
            }
        }
        return {n[0], n[1], n[2], triangle_intersection or sphere_intersection};
    }

    if (render_options.mode == RenderMode::kFull) {
        if (depth <= 0 || (!sphere_intersection && !triangle_intersection)) {
            return {0, 0, 0, false};
        }

        bool hit_sphere;
        if (!triangle_intersection) {
            hit_sphere = true;
        } else if (!sphere_intersection) {
            hit_sphere = false;
        } else {
            hit_sphere = sphere_intersection->GetDistance() < triangle_intersection->GetDistance();
        }

        auto* material = hit_sphere ? sphere_object_ptr->material : object_ptr->material;
        const Vector position =
            hit_sphere ? sphere_intersection->GetPosition() : triangle_intersection->GetPosition();
        Vector n = hit_sphere ? sphere_intersection->GetNormal()
                              : ChooseNormal(object_ptr, triangle_intersection);
        const Vector v = -1 * pixel_ray.GetDirection();

        n.Normalize();

        // I = illumination
        // I_base = sum of illumination from visible sources
        // I_comp = sum of illumination from reflection and refraction of given ray

        // At point p:
        // I_p = I_base + I_comp
        // I_base = Ka + Ke + al_0 * (\sum_{m \in Lights} Kd * I_d(p, m) + Ks * I_s(p, m))
        // I_comp = al_1 * I_reflect(p) + al_2 * I_refract(p)

        Vector i_lights(0, 0, 0);
        for (auto& light : scene.GetLights()) {
            if (IsVisible(scene, position, light, hit_sphere ? nullptr : object_ptr,
                          hit_sphere ? sphere_object_ptr : nullptr)) {  // Light is visible
                Vector l = light.position - position;
                l.Normalize();

                const double dot_n_l = DotProduct(n, l);
                if (dot_n_l > 0) {  // Light comes from front side
                    // Diffuse: Kd * I_d(p, m)
                    i_lights += dot_n_l * light.intensity * material->diffuse_color;

                    // Specular: Ks * I_s(p, m)
                    Vector r = 2 * dot_n_l * n - l;
                    r.Normalize();
                    const double dot_r_v = DotProduct(r, v);
                    if (!inside && dot_r_v > 0) {
                        i_lights += std::pow(dot_r_v, material->specular_exponent) *
                                    light.intensity * material->specular_color;
                    }
                }
            }
        }
        Vector i_base =
            material->ambient_color + material->intensity + material->albedo[0] * i_lights;

        Vector i_comp;
        // Reflect
        Vector reflect_color(0, 0, 0);
        if (!inside && material->albedo[1] > 0) {
            const Vector reflect_dir = Reflect(pixel_ray.GetDirection(), n);
            const Ray reflect_ray(position + 1e-9 * reflect_dir, reflect_dir);
            auto [r, g, b, is_intersected] =
                TraceRay(scene, reflect_ray, render_options, depth - 1, inside);
            reflect_color = Vector(r, g, b);
        }
        // Refract
        Vector refract_color(0, 0, 0);
        if (material->albedo[2] > 0) {
            double eta = inside ? material->refraction_index : 1. / material->refraction_index;
            std::optional<Vector> refract_dir = Refract(pixel_ray.GetDirection(), n, eta);
            if (refract_dir) {
                const Ray refract_ray(position + 1e-9 * *refract_dir, *refract_dir);
                auto [r, g, b, is_intersected] =
                    TraceRay(scene, refract_ray, render_options, depth - 1, !inside);
                refract_color = Vector(r, g, b);
            }
        }
        i_comp = material->albedo[1] * reflect_color +
                 (inside ? 1. : material->albedo[2]) * refract_color;

        Vector i_p = i_base + i_comp;
        return {i_p[0], i_p[1], i_p[2], true};
    }

    throw std::runtime_error{"Not implemented"};
}
