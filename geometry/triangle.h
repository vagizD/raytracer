#pragma once

#include "vector.h"

#include <cstddef>

class Triangle {
public:
    Triangle(const Vector& a, const Vector& b, const Vector& c) : pts_({a, b, c}) {
    }

    const Vector& operator[](size_t ind) const {
        return pts_[ind];
    }
    double Area() const {
        const Vector dir_b = pts_[1] - pts_[0];
        const Vector dir_c = pts_[2] - pts_[0];
        return 0.5 * Length(CrossProduct(dir_b, dir_c));
    }

private:
    std::array<Vector, 3> pts_;
};
