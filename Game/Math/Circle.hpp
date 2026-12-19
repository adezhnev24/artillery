#pragma once

class Circle {
private:
    double cx_, cy_, rad_; // центр и радиус
public:
    Circle(double cx, double cy, double rad);

    double cx() const;
    double cy() const;
    double rad() const;

    void moveBy(double dx, double dy);
};