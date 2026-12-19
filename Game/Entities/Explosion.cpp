#include "Explosion.hpp"

#include <algorithm>

#include "../Math/Validation.hpp"

Explosion::Explosion(double cx, double cy, double rad, double duration)
    : area_(cx, cy, rad), duration_(duration), remaining_(duration) {
    require_positive(duration, "Explosion duration");
}

const Circle& Explosion::area() const { return area_; }
bool Explosion::is_alive() const { return remaining_ > 0.0; }
double Explosion::duration() const { return duration_; }
double Explosion::remaining() const { return remaining_; }
double Explosion::remaining_ratio() const { return remaining_ / duration_; }

void Explosion::update(double dt) {
    require_non_negative(dt, "Time step dt");
    if (remaining_ <= 0.0) return;

    remaining_ = std::max(0.0, remaining_ - dt);
}