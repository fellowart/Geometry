#include "triangle.hpp"
#include "vector.hpp"
#include <cmath>
#include <stdexcept>

namespace {
Point circumcenter(const Point& a, const Point& b, const Point& c) {
    double determinant = 2 * (a.x * (b.y - c.y)
        + b.x * (c.y - a.y) + c.x * (a.y - b.y));

    if (std::abs(determinant) < 1e-10) {
        throw std::invalid_argument("Degenerate triangle");
    }

    double aa = a.x * a.x + a.y * a.y;
    double bb = b.x * b.x + b.y * b.y;
    double cc = c.x * c.x + c.y * c.y;

    return {
        (aa * (b.y - c.y) + bb * (c.y - a.y) + cc * (a.y - b.y)) / determinant,
        (aa * (c.x - b.x) + bb * (a.x - c.x) + cc * (b.x - a.x)) / determinant
    };
}
}

Triangle::Triangle(const Point& a, const Point& b, const Point& c)
    : Polygon({a, b, c}) {
    if (std::abs(Cross(Vector(a, b), Vector(a, c))) < 1e-10) {
        throw std::invalid_argument("Degenerate triangle");
    }
}

Circle Triangle::CircumscribedCircle() const {
    Point center = circumcenter(vertices_[0], vertices_[1], vertices_[2]);
    return Circle(center, Distance(center, vertices_[0]));
}

Circle Triangle::InscribedCircle() const {
    double a = Distance(vertices_[1], vertices_[2]);
    double b = Distance(vertices_[0], vertices_[2]);
    double c = Distance(vertices_[0], vertices_[1]);
    double perimeter = a + b + c;

    Point center{
        (a * vertices_[0].x + b * vertices_[1].x + c * vertices_[2].x) / perimeter,
        (a * vertices_[0].y + b * vertices_[1].y + c * vertices_[2].y) / perimeter
    };

    return Circle(center, 2 * Area() / perimeter);
}

Point Triangle::Centroid() const {
    return {
        (vertices_[0].x + vertices_[1].x + vertices_[2].x) / 3,
        (vertices_[0].y + vertices_[1].y + vertices_[2].y) / 3
    };
}

Point Triangle::Orthocenter() const {
    Point center = circumcenter(vertices_[0], vertices_[1], vertices_[2]);
    Point centroid = Centroid();
    return {
        3 * centroid.x - 2 * center.x,
        3 * centroid.y - 2 * center.y
    };
}

Line Triangle::EulerLine() const {
    Point center = circumcenter(vertices_[0], vertices_[1], vertices_[2]);
    Point orthocenter = Orthocenter();

    if (Distance(center, orthocenter) < 1e-10) {
        return Line(vertices_[0], vertices_[1]);
    }
    return Line(center, orthocenter);
}

Circle Triangle::NinePointsCircle() const {
    Circle circumscribed = CircumscribedCircle();
    Point orthocenter = Orthocenter();
    Point center = circumscribed.Center();
    Point ninePointsCenter{
        (orthocenter.x + center.x) / 2,
        (orthocenter.y + center.y) / 2
    };

    return Circle(ninePointsCenter, circumscribed.Radius() / 2);
}
