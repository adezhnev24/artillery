#include "Rectangle.hpp"
#include "Validation.hpp"

Rectangle::Rectangle(double x, double y, double w, double h) : x_(x), y_(y), w_(w), h_(h) {
    require_finite(x, "Rectangle x");
    require_finite(y, "Rectangle y");
    require_positive(w, "Rectangle width");
    require_positive(h, "Rectangle height");
}

double Rectangle::x() const { return x_; }
double Rectangle::y() const { return y_; }
double Rectangle::w() const { return w_; }
double Rectangle::h() const { return h_; }

double Rectangle::right() const { return x_ + w_; }
double Rectangle::top() const { return y_ + h_; }

void Rectangle::moveBy(double dx, double dy) {
    require_finite(dx, "Rectangle displacement dx");
    require_finite(dy, "Rectangle displacement dy");
    x_ += dx;
    y_ += dy;
}