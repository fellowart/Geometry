#include "rectangle.hpp"
#include "vector.hpp"
#include <algorithm>
#include <stdexcept>

Rectangle::Rectangle(const Point& p, const Point& q, double ratio)
    : Polygon([&]() {
        if (ratio < 0) {
            throw std::invalid_argument("Ratio must not be negative");
        }

        Vector diagonal(p, q);
        if (diagonal.Length() == 0) {
            throw std::invalid_argument("Rectangle diagonal must be nonzero");
        }

        if (ratio == 0) {
            return std::vector<Point>{p, p, q, q};
        }

        double r = std::min(ratio, 1.0 / ratio);
        double r2 = r * r;
        double denominator = r2 + 1;
        Vector side{
            (r2 * diagonal.x - r * diagonal.y) / denominator,
            (r2 * diagonal.y + r * diagonal.x) / denominator
        };
        Vector otherSide = diagonal - side;

        return std::vector<Point>{p, p + side, q, p + otherSide};
    }()) {
}

Point Rectangle::Center() const {
    return {
        (vertices_[0].x + vertices_[2].x) / 2,
        (vertices_[0].y + vertices_[2].y) / 2
    };
}

std::pair<Line, Line> Rectangle::Diagonals() const {
    return {
        Line(vertices_[0], vertices_[2]),
        Line(vertices_[1], vertices_[3])
    };
}
