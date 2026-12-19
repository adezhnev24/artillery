#include "Circle.hpp"
#include "Validation.hpp"

Circle::Circle(double cx, double cy, double rad) : cx_(cx), cy_(cy), rad_(rad) {
    require_finite(cx, "Circle center cx");
    require_finite(cy, "Circle center cy");
    require_positive(rad, "Circle radius");
}

double Circle::cx() const { return cx_; }
double Circle::cy() const { return cy_; }
double Circle::rad() const { return rad_; }

void Circle::moveBy(double dx, double dy) {
    require_finite(dx, "Circle displacement dx");
    require_finite(dy, "Circle displacement dy");
    cx_ += dx;
    cy_ += dy;
}