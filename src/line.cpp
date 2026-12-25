#include "line.hpp"
#include <cmath>
#include <stdexcept>

namespace {
constexpr double EPS = 1e-9;

void normalize(double& a, double& b, double& c) {
    double length = std::hypot(a, b);
    if (length < EPS) {
        throw std::invalid_argument("Invalid line");
    }

    a /= length;
    b /= length;
    c /= length;

    if (a < -EPS || (std::abs(a) <= EPS && b < 0)) {
        a = -a;
        b = -b;
        c = -c;
    }
}
}

Line::Line(const Point& first, const Point& second)
    : a(first.y - second.y),
      b(second.x - first.x),
      c(first.x * second.y - second.x * first.y) {
    normalize(a, b, c);
}

Line::Line(double slope, double intercept)
    : a(-slope), b(1), c(-intercept) {
    normalize(a, b, c);
}

Line::Line(const Point& point, double slope)
    : a(-slope), b(1), c(slope * point.x - point.y) {
    normalize(a, b, c);
}

bool Line::operator==(const Line& other) const {
    return std::abs(a - other.a) < EPS
        && std::abs(b - other.b) < EPS
        && std::abs(c - other.c) < EPS;
}

bool Line::operator!=(const Line& other) const {
    return !(*this == other);
}

double Distance(const Point& point, const Line& line) {
    return std::abs(line.a * point.x + line.b * point.y + line.c);
}

double Distance(const Line& line, const Point& point) {
    return Distance(point, line);
}
