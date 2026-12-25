#pragma once

#include "shape.hpp"
#include <cstddef>
#include <initializer_list>
#include <vector>

class Polygon : public Shape {
protected:
    std::vector<Point> vertices_;

public:
    explicit Polygon(const std::vector<Point>& vertices);
    Polygon(std::initializer_list<Point> vertices);

    size_t VerticesCount() const;
    const std::vector<Point>& GetVertices() const;
    bool IsConvex() const;

    double Perimeter() const override;
    double Area() const override;
    bool ContainsPoint(const Point& point) const override;
    bool operator==(const Shape& other) const override;
    bool IsCongruentTo(const Shape& other) const override;
    bool IsSimilarTo(const Shape& other) const override;

    void Rotate(const Point& center, double angle) override;
    void Reflect(const Point& center) override;
    void Reflect(const Line& axis) override;
    void Scale(const Point& center, double coefficient) override;
};
