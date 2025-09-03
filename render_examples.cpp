#include "rendering/raytracer.h"
#include <numbers>
#include <iostream>


int main() {
    const std::filesystem::path dir_path = std::filesystem::current_path().parent_path();
    {
        const std::filesystem::path object_path = "objects/box_spheres/cube.obj";
        const std::filesystem::path output_path = "objects/box_spheres/box_spheres.png";

        CameraOptions camera_options{.screen_width = 640,
                          .screen_height = 480,
                          .fov = std::numbers::pi / 3,
                          .look_from = {0., .7, 1.75},
                          .look_to = {0., .7, 0.}};
        MakeRendering(dir_path / object_path, camera_options, {4, RenderMode::kFull}, dir_path / output_path);
        std::cout << "Rendering finished: " << object_path << std::endl;
    }
    {
        const std::filesystem::path object_path = "objects/classic_box/CornellBox.obj";
        const std::filesystem::path output_path = "objects/classic_box/classic_box.png";

        CameraOptions camera_options{.screen_width = 500,
                                  .screen_height = 500,
                                  .look_from = {-.5, 1.5, .98},
                                  .look_to = {0., 1., 0.}};
        MakeRendering(dir_path / object_path, camera_options, {4, RenderMode::kFull}, dir_path / output_path);
        std::cout << "Rendering finished: " << object_path << std::endl;
    }
    {
        const std::filesystem::path object_path = "objects/deer/CERF_Free.obj";
        const std::filesystem::path output_path = "objects/deer/deer.png";

        CameraOptions camera_options{.screen_width = 500,
                                  .screen_height = 500,
                                  .look_from = {100., 200., 150.},
                                  .look_to = {0., 100., 0.}};
        MakeRendering(dir_path / object_path, camera_options, {1, RenderMode::kFull}, dir_path / output_path);
        std::cout << "Rendering finished: " << object_path << std::endl;
    }
    {
        const std::filesystem::path object_path = "objects/distorted_box/CornellBox.obj";
        const std::filesystem::path output_path = "objects/distorted_box/distorted_box.png";

        CameraOptions camera_options{.screen_width = 500,
                                  .screen_height = 500,
                                  .look_from = {-0.5, 1.5, 1.98},
                                  .look_to = {0., 1., 0.}};
        MakeRendering(dir_path / object_path, camera_options, {4, RenderMode::kFull}, dir_path / output_path);
        std::cout << "Rendering finished: " << object_path << std::endl;
    }
    {
        const std::filesystem::path object_path = "objects/mirrors/scene.obj";
        const std::filesystem::path output_path = "objects/mirrors/mirrors.png";

        CameraOptions camera_options{.screen_width = 800,
                                  .screen_height = 600,
                                  .look_from = {2., 1.5, -.1},
                                  .look_to = {1., 1.2, -2.8}};
        MakeRendering(dir_path / object_path, camera_options, {9, RenderMode::kFull}, dir_path / output_path);
        std::cout << "Rendering finished: " << object_path << std::endl;
    }
    {
        const std::filesystem::path object_path = "objects/shading_parts/scene.obj";
        const std::filesystem::path output_path = "objects/shading_parts/shading_parts.png";

        CameraOptions camera_options{640, 480};
        MakeRendering(dir_path / object_path, camera_options, {4, RenderMode::kFull}, dir_path / output_path);
        std::cout << "Rendering finished: " << object_path << std::endl;
    }
    {
        const std::filesystem::path object_path = "objects/triangle/scene.obj";
        const std::filesystem::path output_path = "objects/triangle/triangle.png";

        CameraOptions camera_options{.screen_width = 640,
                                  .screen_height = 480,
                                  .look_from = {0., 2., 0.},
                                  .look_to = {0., 0., 0.}};
        MakeRendering(dir_path / object_path, camera_options, {1, RenderMode::kFull}, dir_path / output_path);
        std::cout << "Rendering finished: " << object_path << std::endl;
    }
}
