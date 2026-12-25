#include "vector.hpp"
#include <cmath>
#include <stdexcept>

double Vector::Length() const {
    return std::hypot(x, y);
}

Vector Vector::operator+(const Vector& other) const {
    return {x + other.x, y + other.y};
}

Vector Vector::operator-(const Vector& other) const {
    return {x - other.x, y - other.y};
}

Vector Vector::operator*(double coefficient) const {
    return {x * coefficient, y * coefficient};
}

Vector Vector::operator/(double coefficient) const {
    if (std::abs(coefficient) < 1e-12) {
        throw std::invalid_argument("Zero division");
    }
    return {x / coefficient, y / coefficient};
}

Vector operator*(double coefficient, const Vector& vector) {
    return vector * coefficient;
}

double Dot(const Vector& first, const Vector& second) {
    return first.x * second.x + first.y * second.y;
}

double Cross(const Vector& first, const Vector& second) {
    return first.x * second.y - first.y * second.x;
}

Point operator+(const Point& point, const Vector& vector) {
    return {point.x + vector.x, point.y + vector.y};
}

Point operator-(const Point& point, const Vector& vector) {
    return {point.x - vector.x, point.y - vector.y};
}

Vector operator-(const Point& first, const Point& second) {
    return {first.x - second.x, first.y - second.y};
}
