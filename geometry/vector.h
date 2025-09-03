#pragma once

#include <array>
#include <cstddef>
#include <cmath>

class Vector {
public:
    Vector() : data_({0, 0, 0}) {
    }
    Vector(double x, double y, double z) : data_({x, y, z}) {
    }

    double& operator[](size_t ind) {
        return data_[ind];
    }
    double operator[](size_t ind) const {
        return data_[ind];
    }

    void Normalize();
    double Sum() const;

    friend Vector operator*(const Vector& lhs, const Vector& rhs) noexcept {
        return {lhs[0] * rhs[0], lhs[1] * rhs[1], lhs[2] * rhs[2]};
    }

    friend Vector operator+(const Vector& lhs, const Vector& rhs) noexcept {
        return {lhs[0] + rhs[0], lhs[1] + rhs[1], lhs[2] + rhs[2]};
    }

    friend Vector operator-(const Vector& lhs, const Vector& rhs) noexcept {
        return {lhs[0] - rhs[0], lhs[1] - rhs[1], lhs[2] - rhs[2]};
    }

    friend Vector operator*(const double s, const Vector v) noexcept {
        return {v[0] * s, v[1] * s, v[2] * s};
    }

    friend Vector operator+(const double s, const Vector v) noexcept {
        return {v[0] + s, v[1] + s, v[2] + s};
    }

    friend Vector operator-(const double s, const Vector v) noexcept {
        return {v[0] - s, v[1] - s, v[2] - s};
    }

    friend Vector operator/(const Vector v, const double s) noexcept {
        return 1.0 / s * v;
    }

    void operator*=(const Vector& rhs) noexcept {
        data_[0] *= rhs[0];
        data_[1] *= rhs[1];
        data_[2] *= rhs[2];
    }

    void operator+=(const Vector& rhs) noexcept {
        data_[0] += rhs[0];
        data_[1] += rhs[1];
        data_[2] += rhs[2];
    }

    void operator-=(const Vector& rhs) noexcept {
        data_[0] -= rhs[0];
        data_[1] -= rhs[1];
        data_[2] -= rhs[2];
    }

    void operator*=(const double s) noexcept {
        data_[0] *= s;
        data_[1] *= s;
        data_[2] *= s;
    }

    void operator+=(const double s) noexcept {
        data_[0] += s;
        data_[1] += s;
        data_[2] += s;
    }

    void operator-=(const double s) noexcept {
        data_[0] -= s;
        data_[1] -= s;
        data_[2] -= s;
    }

    bool operator==(const Vector& v) const noexcept {
        for (size_t i = 0; i < 3; ++i) {
            if (v[i] != data_[i]) {
                return false;
            }
        }
        return true;
    }

private:
    std::array<double, 3> data_;
};

double DotProduct(const Vector& a, const Vector& b);
Vector CrossProduct(const Vector& a, const Vector& b);
double Length(const Vector& v);

double DotProduct(const Vector& a, const Vector& b) {
    return (a * b).Sum();
}

Vector CrossProduct(const Vector& a, const Vector& b) {
    const double x = a[1] * b[2] - a[2] * b[1];
    const double y = a[2] * b[0] - a[0] * b[2];
    const double z = a[0] * b[1] - a[1] * b[0];
    return {x, y, z};
}

double Length(const Vector& v) {
    return std::sqrt((v * v).Sum());
}

inline void Vector::Normalize() {
    if (const double l = Length(*this)) {
        *this *= 1.0 / l;
    }
}

inline double Vector::Sum() const {
    double sum = 0;
    for (size_t i = 0; i < 3; ++i) {
        sum += data_[i];
    }
    return sum;
}
