#pragma once

#include "options/render_options.h"
#include "image.h"

#include <cmath>

struct RGBFloat {
    double r, g, b;
    bool is_intersected;
};

class ImageFloat {
public:
    ImageFloat() = delete;
    ImageFloat(const int width, const int height) : width_(width), height_(height) {
        image_ = new RGBFloat[width_ * height_];
    }

    ~ImageFloat() {
        delete[] image_;
    }

    void GammaCorrection(double pow) const;
    void ToneMapping(const RenderOptions& render_options) const;
    void ConvertImageFloatToInt(Image& image) const;

    void SetPixel(const RGBFloat& rgb_float, const int row, const int col) const {
        image_[row * width_ + col] = rgb_float;
    }
    const RGBFloat& GetPixel(const int row, const int col) const {
        return image_[row * width_ + col];
    }
    const RGBFloat& GetPixel(const int i) const {
        return image_[i];
    }
    int Size() const noexcept {
        return width_ * height_;
    }
    int Width() const noexcept {
        return width_;
    }
    int Height() const noexcept {
        return height_;
    }

private:
    const int width_, height_;
    RGBFloat* image_;
};

void ImageFloat::GammaCorrection(const double pow) const {
    for (int i = 0; i < this->Size(); ++i) {
        image_[i].r = std::pow(image_[i].r, pow);
        image_[i].g = std::pow(image_[i].g, pow);
        image_[i].b = std::pow(image_[i].b, pow);
    }
}

void ImageFloat::ToneMapping(const RenderOptions& render_options) const {
    if (render_options.mode == RenderMode::kDepth) {
        double max_val = 0;
        for (int i = 0; i < this->Size(); ++i) {
            if (image_[i].is_intersected) {
                max_val = std::max(max_val, image_[i].r);
            }
        }
        if (max_val > 1e-12) {
            const double mult = 1.0 / max_val;
            for (int i = 0; i < this->Size(); ++i) {
                if (image_[i].is_intersected) {
                    image_[i].r *= mult;
                    image_[i].g *= mult;
                    image_[i].b *= mult;
                }
            }
        }
    } else if (render_options.mode == RenderMode::kNormal) {
        for (int i = 0; i < this->Size(); ++i) {
            if (image_[i].is_intersected) {
                image_[i].r = 0.5 * (image_[i].r + 1.0);
                image_[i].g = 0.5 * (image_[i].g + 1.0);
                image_[i].b = 0.5 * (image_[i].b + 1.0);
            }
        }
    } else if (render_options.mode == RenderMode::kFull) {
        double max_val = 0;
        for (int i = 0; i < this->Size(); ++i) {
            if (image_[i].is_intersected) {
                max_val = std::max(max_val, image_[i].r);
                max_val = std::max(max_val, image_[i].g);
                max_val = std::max(max_val, image_[i].b);
            }
        }
        if (max_val > 1e-12) {
            for (int i = 0; i < this->Size(); ++i) {
                if (image_[i].is_intersected) {
                    image_[i].r *= (1 + image_[i].r / (max_val * max_val)) / (1 + image_[i].r);
                    image_[i].g *= (1 + image_[i].g / (max_val * max_val)) / (1 + image_[i].g);
                    image_[i].b *= (1 + image_[i].b / (max_val * max_val)) / (1 + image_[i].b);
                }
            }
        }
    } else {
        throw std::runtime_error{"Not implemented"};
    }
}

void ImageFloat::ConvertImageFloatToInt(Image& image) const {
    for (int col = 0; col < this->Width(); ++col) {
        for (int row = 0; row < this->Height(); ++row) {
            image.SetPixel({static_cast<int>(image_[row * width_ + col].r * 255),
                            static_cast<int>(image_[row * width_ + col].g * 255),
                            static_cast<int>(image_[row * width_ + col].b * 255)},
                           row, col);
        }
    }
}
