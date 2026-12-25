#pragma once
#include "polygon.hpp"
#include "circle.hpp"

class Triangle : public Polygon {
public:
    Triangle(const Point& a, const Point& b, const Point& c);
    Circle CircumscribedCircle() const;
    Circle InscribedCircle() const;
    Point Centroid() const;
    Point Orthocenter() const;
    Line EulerLine() const;
    Circle NinePointsCircle() const;
};
