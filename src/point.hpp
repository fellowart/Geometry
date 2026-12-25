#pragma once

#include <cmath>

struct Point {
    double x = 0.0;
    double y = 0.0;

    Point() = default;
    Point(double x_, double y_) : x(x_), y(y_) {}

    bool operator==(const Point& other) const;
    bool operator!=(const Point& other) const;
};

double Distance(const Point& first, const Point& second);
