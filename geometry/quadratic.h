#pragma once

#include <stdexcept>
#include <cmath>

enum class RootCount { kZero, kOne, kTwo, kInf };

struct Roots {
    RootCount count;
    double first;
    double second;
};

Roots SolveQuadratic(double a, double b, double c) {
    if (a == 0 && b == 0) {
        if (c == 0) {
            return Roots{RootCount::kInf, 0, 0};
        }
        return Roots{RootCount::kZero, 0, 0};
    }
    if (a == 0) {  // b != 0
        return Roots{RootCount::kOne, -c / b, 0};
    }
    if (b == 0) {  // a != 0
        if (c == 0) {
            return Roots{RootCount::kOne, 0, 0};
        }
        if (const double dd = -c / a; dd > 0) {
            return Roots{RootCount::kTwo, -std::sqrt(dd), std::sqrt(dd)};
        }
        return Roots{RootCount::kZero, 0, 0};
    }
    if (c == 0) {  // a != 0, b != 0
        double x1 = -b / a;
        double x2 = 0;
        if (x1 > x2) {
            std::swap(x1, x2);
        }
        return Roots{RootCount::kTwo, x1, x2};
    }
    const double dd = b * b - 4 * a * c;
    if (dd < 0) {
        return Roots{RootCount::kZero, 0, 0};
    }
    if (dd == 0) {
        return Roots{RootCount::kOne, -b / (2 * a), 0};
    }
    const double sd = std::sqrt(dd);
    double x1 = (-b - sd) / (2 * a);
    double x2 = (-b + sd) / (2 * a);
    if (x1 > x2) {
        std::swap(x1, x2);
    }
    return Roots{RootCount::kTwo, x1, x2};
}
