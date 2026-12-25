#include "circle.hpp"
#include <stdexcept>

Circle::Circle(const Point& center, double radius)
    : Ellipse(center, center, 2 * radius) {
    if (radius < 0) {
        throw std::invalid_argument("Negative radius");
    }
}

double Circle::Radius() const {
    return A();
}
