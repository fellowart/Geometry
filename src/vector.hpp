#pragma once

#include "point.hpp"

struct Vector {
    double x = 0.0;
    double y = 0.0;

    Vector() = default;
    Vector(double x_, double y_) : x(x_), y(y_) {}
    Vector(const Point& from, const Point& to)
        : x(to.x - from.x), y(to.y - from.y) {}

    double Length() const;
    Vector operator+(const Vector& other) const;
    Vector operator-(const Vector& other) const;
    Vector operator*(double coefficient) const;
    Vector operator/(double coefficient) const;
};

Vector operator*(double coefficient, const Vector& vector);
double Dot(const Vector& first, const Vector& second);
double Cross(const Vector& first, const Vector& second);
Point operator+(const Point& point, const Vector& vector);
Point operator-(const Point& point, const Vector& vector);
Vector operator-(const Point& first, const Point& second);
