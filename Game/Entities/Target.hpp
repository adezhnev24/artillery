#pragma once
#include "../Math/Rectangle.hpp"

class Target {
private:
    Rectangle r_;
    double vx_;
    double minX_, maxX_;
    bool alive_;

public:
    Target(const Rectangle& r, double vx, double minX, double maxX);

    const Rectangle& rect() const;
    double vx() const;
    double minX() const;
    double maxX() const;
    bool is_alive() const;
    void kill();

    void update(double dt);
};