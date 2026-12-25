#include "point.hpp"
#include <cmath>

namespace {
constexpr double EPS = 1e-9;
}

bool Point::operator==(const Point& other) const {
    return std::abs(x - other.x) <= EPS && std::abs(y - other.y) <= EPS;
}

bool Point::operator!=(const Point& other) const {
    return !(*this == other);
}

double Distance(const Point& first, const Point& second) {
    return std::hypot(first.x - second.x, first.y - second.y);
}
