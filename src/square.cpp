#include "square.hpp"

Square::Square(const Point& first, const Point& opposite)
    : Rectangle(first, opposite, 1.0) {
}

Circle Square::CircumscribedCircle() const {
    return Circle(Center(), Distance(vertices_[0], vertices_[2]) / 2);
}

Circle Square::InscribedCircle() const {
    return Circle(Center(), Distance(vertices_[0], vertices_[1]) / 2);
}
