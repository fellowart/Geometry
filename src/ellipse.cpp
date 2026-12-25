#include "ellipse.hpp"
#include "vector.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace {
constexpr double EPS = 1e-9;

bool equal(double a, double b) {
    return std::abs(a - b) <= EPS * std::max({1.0, std::abs(a), std::abs(b)});
}

Point rotatePoint(const Point& point, const Point& center, double angle) {
    double x = point.x - center.x;
    double y = point.y - center.y;
    double cosine = std::cos(angle);
    double sine = std::sin(angle);

    return {
        center.x + x * cosine - y * sine,
        center.y + x * sine + y * cosine
    };
}
}

Ellipse::Ellipse(const Point& p, const Point& q, double sum)
    : f1_(p), f2_(q), sum_(sum) {
    if (sum < 0) {
        throw std::invalid_argument("Invalid ellipse parameters");
    }

    center_ = {(p.x + q.x) / 2, (p.y + q.y) / 2};
    major_angle_ = Distance(p, q) < EPS
        ? 0
        : std::atan2(q.y - p.y, q.x - p.x);
}

std::pair<Point, Point> Ellipse::Focuses() const {
    return {f1_, f2_};
}

Point Ellipse::Center() const {
    return center_;
}

double Ellipse::A() const {
    return sum_ / 2;
}

double Ellipse::B() const {
    double a = A();
    double c = Distance(f1_, f2_) / 2;
    return std::sqrt(std::max(0.0, a * a - c * c));
}

double Ellipse::MajorAngle() const {
    return major_angle_;
}

double Ellipse::Eccentricity() const {
    double a = A();
    if (a < EPS) {
        return 0;
    }
    return Distance(f1_, f2_) / (2 * a);
}

std::pair<Line, Line> Ellipse::Directrices() const {
    double e = Eccentricity();
    if (e < EPS || e >= 1) {
        throw std::domain_error("Ellipse has no finite directrices");
    }

    double distance = A() / e;
    double cosine = std::cos(major_angle_);
    double sine = std::sin(major_angle_);
    Point p1{center_.x + distance * cosine, center_.y + distance * sine};
    Point p2{center_.x - distance * cosine, center_.y - distance * sine};
    Vector direction{-sine, cosine};

    return {
        Line(p1 + direction, p1 - direction),
        Line(p2 + direction, p2 - direction)
    };
}

double Ellipse::Perimeter() const {
    double a = A();
    double b = B();

    if (a < EPS) {
        return 0;
    }
    if (b < EPS) {
        return 4 * a;
    }

    return 4 * a * std::comp_ellint_2(Eccentricity());
}

double Ellipse::Area() const {
    return std::acos(-1.0) * A() * B();
}

bool Ellipse::ContainsPoint(const Point& point) const {
    double a = A();
    double b = B();

    if (a < EPS || b < EPS) {
        return Distance(point, center_) < EPS;
    }

    double x = point.x - center_.x;
    double y = point.y - center_.y;
    double cosine = std::cos(major_angle_);
    double sine = std::sin(major_angle_);
    double u = x * cosine + y * sine;
    double v = -x * sine + y * cosine;

    return u * u / (a * a) + v * v / (b * b) <= 1 + EPS;
}

bool Ellipse::operator==(const Shape& shape) const {
    auto ellipse = dynamic_cast<const Ellipse*>(&shape);
    if (ellipse == nullptr) {
        return false;
    }

    bool sameSize = equal(A(), ellipse->A()) && equal(B(), ellipse->B());
    bool sameCenter = equal(center_.x, ellipse->center_.x)
        && equal(center_.y, ellipse->center_.y);
    bool isCircle = equal(A(), B());
    bool sameDirection = isCircle
        || equal(std::abs(std::cos(major_angle_ - ellipse->major_angle_)), 1);

    return sameSize && sameCenter && sameDirection;
}

bool Ellipse::IsCongruentTo(const Shape& shape) const {
    auto ellipse = dynamic_cast<const Ellipse*>(&shape);
    return ellipse != nullptr
        && equal(A(), ellipse->A())
        && equal(B(), ellipse->B());
}

bool Ellipse::IsSimilarTo(const Shape& shape) const {
    auto ellipse = dynamic_cast<const Ellipse*>(&shape);
    if (ellipse == nullptr || A() < EPS || ellipse->A() < EPS) {
        return false;
    }

    return equal(B() / A(), ellipse->B() / ellipse->A());
}

void Ellipse::Rotate(const Point& center, double degrees) {
    double angle = degrees * std::acos(-1.0) / 180.0;
    f1_ = rotatePoint(f1_, center, angle);
    f2_ = rotatePoint(f2_, center, angle);
    center_ = rotatePoint(center_, center, angle);
    major_angle_ += angle;
}

void Ellipse::Reflect(const Point& center) {
    f1_ = {2 * center.x - f1_.x, 2 * center.y - f1_.y};
    f2_ = {2 * center.x - f2_.x, 2 * center.y - f2_.y};
    center_ = {2 * center.x - center_.x, 2 * center.y - center_.y};
}

void Ellipse::Reflect(const Line& line) {
    auto reflectPoint = [&line](Point& point) {
        double distance = line.a * point.x + line.b * point.y + line.c;
        point.x -= 2 * distance * line.a;
        point.y -= 2 * distance * line.b;
    };

    reflectPoint(f1_);
    reflectPoint(f2_);
    reflectPoint(center_);
    major_angle_ = 2 * std::atan2(-line.a, line.b) - major_angle_;
}

void Ellipse::Scale(const Point& center, double coefficient) {
    f1_ = {
        center.x + (f1_.x - center.x) * coefficient,
        center.y + (f1_.y - center.y) * coefficient
    };
    f2_ = {
        center.x + (f2_.x - center.x) * coefficient,
        center.y + (f2_.y - center.y) * coefficient
    };
    center_ = {
        center.x + (center_.x - center.x) * coefficient,
        center.y + (center_.y - center.y) * coefficient
    };
    sum_ *= std::abs(coefficient);

    if (coefficient < 0) {
        major_angle_ += std::acos(-1.0);
    }
}
