#pragma once

#include "vector.h"
#include <optional>

class Intersection {
public:
    Intersection(const Vector& position, const Vector& normal, double distance)
        : position_(position), distance_(distance) {
        normal_ = normal;
        normal_.Normalize();
    }

    const Vector& GetPosition() const {
        return position_;
    }
    const Vector& GetNormal() const {
        return normal_;
    }
    double GetDistance() const {
        return distance_;
    }

private:
    Vector position_, normal_;
    double distance_;
};
