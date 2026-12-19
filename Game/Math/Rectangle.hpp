#pragma once

class Rectangle {
private:
    double x_, y_, w_, h_; // (x, y) — левый нижний угол, а также ширина и высота
public:
    Rectangle(double x, double y, double w, double h);

    double x() const;
    double y() const;
    double w() const;
    double h() const;

    double right() const;
    double top() const;

    void moveBy(double dx, double dy);
};