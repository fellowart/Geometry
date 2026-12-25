#pragma once

#include "point.hpp"

class Line {
public:
    double a = 0.0;
    double b = 0.0;
    double c = 0.0;

    Line(const Point& first, const Point& second);
    Line(double slope, double intercept);
    Line(const Point& point, double slope);

    bool operator==(const Line& other) const;
    bool operator!=(const Line& other) const;
};

double Distance(const Point& point, const Line& line);
double Distance(const Line& line, const Point& point);
