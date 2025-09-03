#include "rendering/raytracer.h"
#include "rendering/options/camera_options.h"
#include "rendering/options/render_options.h"
#include "vector.h"
#include <numbers>
#include <iostream>
#include <string>
#include <filesystem>


int main(int argc, char** argv) {
    if (argc < 3) {
        std::cerr << "Usage: render_custom --obj <input.obj> --out <output.png> [options]\n"
        << "Options:\n"
        << "  --width <int>        Screen width (default: 640)\n"
        << "  --height <int>       Screen height (default: 480)\n"
        << "  --fov <double>       Field of view in radians (default: pi/2)\n"
        << "  --from <x> <y> <z>   Look from position (default: 0 0 0)\n"
        << "  --to <x> <y> <z>     Look to position (default: 0 0 -1)\n"
        << "  --depth <int>        Render depth (default: 4)\n"
        << "  --mode <mode>        Render mode: depth, normal, full (default: full)\n";
    return 1;
    }
    CameraOptions camera_options{
        .screen_width = 640,
        .screen_height = 480,
        .fov = std::numbers::pi / 2,
        .look_from = {0, 0, 0},
        .look_to = {0, 0, -1}
    };

    RenderOptions render_options{
        .depth = 1,
        .mode = RenderMode::kFull
    };

    std::filesystem::path object_path;
    std::filesystem::path output_path;
    int i = 1;
    while (i < argc) {
        std::string arg = argv[i];

        if (arg == "--obj") {
            object_path = argv[++i];
        } else if (arg == "--out") {
            output_path = argv[++i];
        } else if (arg == "--width") {
            camera_options.screen_width = std::stoi(argv[++i]);
        } else if (arg == "--height") {
            camera_options.screen_height = std::stoi(argv[++i]);
        } else if (arg == "--fov") {
            camera_options.fov = std::stod(argv[++i]);
        } else if (arg == "--from") {
            double x = std::stod(argv[++i]);
            double y = std::stod(argv[++i]);
            double z = std::stod(argv[++i]);
            camera_options.look_from = {x, y, z};
        } else if (arg == "--to") {
            double x = std::stod(argv[++i]);
            double y = std::stod(argv[++i]);
            double z = std::stod(argv[++i]);
            camera_options.look_to = {x, y, z};
        } else if (arg == "--depth") {
            render_options.depth = std::stoi(argv[++i]);
        } else if (arg == "--mode") {
            std::string mode_str = argv[++i];

            if (mode_str == "depth") {
                render_options.mode = RenderMode::kDepth;
            } else if (mode_str == "normal") {
                render_options.mode = RenderMode::kNormal;
            } else if (mode_str == "full") {
                render_options.mode = RenderMode::kFull;
            } else {
                std::cerr << "Invalid mode: " << mode_str << std::endl;
            return 1;
            }
        } else {
            std::cerr << "Unknown argument: " << arg << std::endl;
            return 1;
        }
        ++i;
    }

    if (object_path.empty() || output_path.empty()) {
        std::cerr << "Missing required arguments: --obj or --out" << std::endl;
        return 1;
    }
    MakeRendering(object_path, camera_options, render_options, output_path);
    std::cout << "Rendering finished: " << object_path << std::endl;
    return 0;
}