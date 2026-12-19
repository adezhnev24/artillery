#pragma once
#include "../Math/Circle.hpp"

class Explosion {
private:
    Circle area_;
    double duration_;
    double remaining_;

public:
    Explosion(double cx, double cy, double rad, double duration);

    const Circle& area() const;
    bool is_alive() const;
    double duration() const;
    double remaining() const; // сколько осталось
    double remaining_ratio() const; // доля остатка в [0, 1] (1 -> 0)

    void update(double dt);
};