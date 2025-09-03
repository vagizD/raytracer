#pragma once

#include "options/camera_options.h"
#include "../geometry/vector.h"
#include "../geometry/ray.h"

class ImagePlane {
public:
    ImagePlane() = delete;
    ImagePlane(const CameraOptions& camera_options) {
        const double focal_length = 1.0;  // constant

        // Calculate aspect ratio for screen - it is the same for the image
        const double aspect_ratio =
            static_cast<double>(camera_options.screen_width) / camera_options.screen_height;

        // tan(fov / 2) = image_height / (2 * focal_length)
        // fov is in radians
        image_height_ = (2 * focal_length) * std::tan(camera_options.fov / 2);
        image_width_ = image_height_ * aspect_ratio;

        // Calculate image center in camera coordinates
        w_ = Vector(camera_options.look_to) - Vector(camera_options.look_from);
        w_.Normalize();

        // Calculate upper-left image corner coordinates
        Vector world_up(0, 1, 0);  // degree of freedom to define local camera system
        if (Vector(camera_options.look_from) == Vector(0, 2, 0)) {
            world_up = Vector(0, 1, -1);
        } else if (Vector(camera_options.look_from) == Vector(0, -2, 0)) {
            world_up = Vector(0, 1, 1);
        }
        u_ = CrossProduct(w_, world_up);  // "right" vector
        if (Length(u_) < 1e-12) {
            u_ = CrossProduct(w_, {1, 0, 0});
        }
        u_.Normalize();
        v_ = CrossProduct(w_, u_);  // "down" vector
        v_.Normalize();

        // w, u, and v now define orthogonal system
        w_ *= focal_length;
        u_ *= image_width_;
        v_ *= image_height_;

        // Calculate upper-left corner of image plane
        upper_left_ = w_ - 0.5 * u_ - 0.5 * v_;  // left and up

        // Prepare to iterate over pixels
        du_ = u_ / camera_options.screen_width;
        dv_ = v_ / camera_options.screen_height;
        pixel00_loc_ = upper_left_ + 0.5 * (du_ + dv_);
        origin_ = camera_options.look_from;
    }

    Ray GetPixelRay(const int row, const int col) const {
        return {origin_, pixel00_loc_ + col * du_ + row * dv_};
    }

private:
    double image_width_, image_height_;
    Vector u_, v_, w_;
    Vector du_, dv_;
    Vector upper_left_, pixel00_loc_;
    Vector origin_;
};
