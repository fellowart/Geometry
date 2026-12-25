#include "polygon.hpp"
#include "vector.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace {
constexpr double EPS = 1e-9;

bool equal(double a, double b) {
    return std::abs(a - b) <= EPS * std::max({1.0, std::abs(a), std::abs(b)});
}

bool sameVertices(const std::vector<Point>& first, const std::vector<Point>& second) {
    size_t n = first.size();
    if (n != second.size()) {
        return false;
    }

    for (size_t shift = 0; shift < n; ++shift) {
        for (int direction : {1, -1}) {
            bool matches = true;

            for (size_t i = 0; i < n; ++i) {
                size_t index = (shift + n + (direction == 1 ? i : n - i) % n) % n;
                if (first[i] != second[index]) {
                    matches = false;
                    break;
                }
            }

            if (matches) {
                return true;
            }
        }
    }

    return false;
}

bool matchDistances(const std::vector<Point>& first,
                    const std::vector<Point>& second, double scale) {
    size_t n = first.size();
    if (n != second.size()) {
        return false;
    }

    for (size_t shift = 0; shift < n; ++shift) {
        for (int direction : {1, -1}) {
            bool matches = true;

            for (size_t i = 0; i < n && matches; ++i) {
                size_t j = (shift + n + (direction == 1 ? i : n - i) % n) % n;

                for (size_t k = 0; k < n; ++k) {
                    size_t l = (shift + n + (direction == 1 ? k : n - k) % n) % n;
                    if (!equal(Distance(first[i], first[k]),
                               Distance(second[j], second[l]) * scale)) {
                        matches = false;
                        break;
                    }
                }
            }

            if (matches) {
                return true;
            }
        }
    }

    return false;
}

double signedAreaTwice(const std::vector<Point>& vertices) {
    double area = 0;
    for (size_t i = 0; i < vertices.size(); ++i) {
        const Point& first = vertices[i];
        const Point& second = vertices[(i + 1) % vertices.size()];
        area += first.x * second.y - first.y * second.x;
    }
    return area;
}

bool onSegment(const Point& point, const Point& first, const Point& second) {
    Vector segment(first, second);
    Vector toPoint(first, point);
    return std::abs(Cross(segment, toPoint)) < EPS
        && Dot(toPoint, Vector(second, point)) <= EPS;
}
}

Polygon::Polygon(const std::vector<Point>& vertices) : vertices_(vertices) {
    if (vertices.size() < 3) {
        throw std::invalid_argument("Polygon needs at least 3 vertices");
    }
}

Polygon::Polygon(std::initializer_list<Point> vertices)
    : Polygon(std::vector<Point>(vertices)) {
}

size_t Polygon::VerticesCount() const {
    return vertices_.size();
}

const std::vector<Point>& Polygon::GetVertices() const {
    return vertices_;
}

bool Polygon::IsConvex() const {
    int sign = 0;
    size_t n = vertices_.size();

    for (size_t i = 0; i < n; ++i) {
        Vector first(vertices_[i], vertices_[(i + 1) % n]);
        Vector second(vertices_[(i + 1) % n], vertices_[(i + 2) % n]);
        double cross = Cross(first, second);

        if (std::abs(cross) < EPS) {
            continue;
        }

        int currentSign = cross > 0 ? 1 : -1;
        if (sign != 0 && sign != currentSign) {
            return false;
        }
        sign = currentSign;
    }

    return true;
}

double Polygon::Perimeter() const {
    double perimeter = 0;
    for (size_t i = 0; i < vertices_.size(); ++i) {
        perimeter += Distance(vertices_[i], vertices_[(i + 1) % vertices_.size()]);
    }
    return perimeter;
}

double Polygon::Area() const {
    return std::abs(signedAreaTwice(vertices_)) / 2;
}

bool Polygon::ContainsPoint(const Point& point) const {
    bool inside = false;
    size_t n = vertices_.size();

    for (size_t i = 0, j = n - 1; i < n; j = i++) {
        const Point& first = vertices_[j];
        const Point& second = vertices_[i];

        if (onSegment(point, first, second)) {
            return true;
        }

        bool crosses = (first.y > point.y) != (second.y > point.y)
            && point.x < (second.x - first.x) * (point.y - first.y)
                / (second.y - first.y) + first.x;

        if (crosses) {
            inside = !inside;
        }
    }

    return inside;
}

bool Polygon::operator==(const Shape& shape) const {
    auto polygon = dynamic_cast<const Polygon*>(&shape);
    return polygon != nullptr && sameVertices(vertices_, polygon->vertices_);
}

bool Polygon::IsCongruentTo(const Shape& shape) const {
    auto polygon = dynamic_cast<const Polygon*>(&shape);
    return polygon != nullptr && matchDistances(vertices_, polygon->vertices_, 1.0);
}

bool Polygon::IsSimilarTo(const Shape& shape) const {
    auto polygon = dynamic_cast<const Polygon*>(&shape);
    if (polygon == nullptr || vertices_.size() != polygon->vertices_.size()) {
        return false;
    }

    double firstPerimeter = Perimeter();
    double secondPerimeter = polygon->Perimeter();
    if (firstPerimeter < EPS || secondPerimeter < EPS) {
        return false;
    }

    return matchDistances(vertices_, polygon->vertices_, firstPerimeter / secondPerimeter);
}

void Polygon::Rotate(const Point& center, double degrees) {
    double angle = degrees * std::acos(-1.0) / 180.0;
    double cosine = std::cos(angle);
    double sine = std::sin(angle);

    for (Point& point : vertices_) {
        double x = point.x - center.x;
        double y = point.y - center.y;
        point = {
            center.x + x * cosine - y * sine,
            center.y + x * sine + y * cosine
        };
    }
}

void Polygon::Reflect(const Point& center) {
    for (Point& point : vertices_) {
        point.x = 2 * center.x - point.x;
        point.y = 2 * center.y - point.y;
    }
}

void Polygon::Reflect(const Line& line) {
    for (Point& point : vertices_) {
        double distance = line.a * point.x + line.b * point.y + line.c;
        point.x -= 2 * distance * line.a;
        point.y -= 2 * distance * line.b;
    }
}

void Polygon::Scale(const Point& center, double coefficient) {
    for (Point& point : vertices_) {
        point.x = center.x + (point.x - center.x) * coefficient;
        point.y = center.y + (point.y - center.y) * coefficient;
    }
}
