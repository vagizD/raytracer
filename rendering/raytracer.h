#pragma once

#include "options/camera_options.h"
#include "options/render_options.h"
#include "image.h"
#include "../reader/scene.h"
#include "image_plane.h"
#include "image_float.h"
#include "utils.h"

#include <filesystem>

Image Render(const std::filesystem::path& path, const CameraOptions& camera_options,
             const RenderOptions& render_options) {
    const ImagePlane image_plane(camera_options);
    const Scene scene = ReadScene(path);
    Image image(camera_options.screen_width, camera_options.screen_height);
    const ImageFloat image_float(camera_options.screen_width,
                                 camera_options.screen_height);  // pointer to data

    for (int col = 0; col < camera_options.screen_width; ++col) {
        for (int row = 0; row < camera_options.screen_height; ++row) {
            Ray pixel_ray = image_plane.GetPixelRay(row, col);
            RGBFloat rgb_float =
                TraceRay(scene, pixel_ray, render_options, render_options.depth, false);
            image_float.SetPixel(rgb_float, row, col);
        }
    }

    image_float.ToneMapping(render_options);
    if (render_options.mode == RenderMode::kFull) {
        image_float.GammaCorrection(1.0 / 2.2);
    }
    image_float.ConvertImageFloatToInt(image);
    return image;
}

void MakeRendering(const std::filesystem::path& object_path,
    const CameraOptions& camera_options,
    const RenderOptions& render_options,
    const std::filesystem::path& output_path) {
    auto image = Render(object_path, camera_options, render_options);
    image.Write(output_path);
}
