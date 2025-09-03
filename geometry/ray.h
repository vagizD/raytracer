#pragma once

#include "vector.h"

class Ray {
public:
    Ray(const Vector& origin, const Vector& direction) : origin_(origin) {
        dir_ = direction;  // copy-constructor called
        dir_.Normalize();
    }

    const Vector& GetOrigin() const {
        return origin_;
    }
    const Vector& GetDirection() const {
        return dir_;
    }

private:
    Vector origin_, dir_;
};
