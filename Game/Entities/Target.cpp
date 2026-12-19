#include "Target.hpp"

#include "../../AD_lib/exceptions.hpp"
#include "../Math/Validation.hpp"

Target::Target(const Rectangle& r, double vx, double minX, double maxX)
    : r_(r), vx_(vx), minX_(minX), maxX_(maxX), alive_(true) {
    require_finite(vx, "Target velocity vx");
    require_ordered(minX, maxX, "Target minX", "Target maxX");
    if (!(r.x() >= minX && r.right() <= maxX)) {
        throw Invalid_Argument("Target rectangle must fit inside [minX, maxX]!");
    }
}

const Rectangle& Target::rect() const { return r_; }
double Target::vx() const { return vx_; }
double Target::minX() const { return minX_; }
double Target::maxX() const { return maxX_; }
bool Target::is_alive() const { return alive_; }
void Target::kill() { alive_ = false; }

void Target::update(double dt) {
    require_non_negative(dt, "Time step dt");
    if (!alive_) return;

    const double dx = vx_ * dt;
    r_.moveBy(dx, 0.0);

    if (r_.right() > maxX_) {
        r_.moveBy(maxX_ - r_.right(), 0.0);
        if (vx_ > 0.0) vx_ = -vx_;
    } else if (r_.x() < minX_) {
        r_.moveBy(minX_ - r_.x(), 0.0);
        if (vx_ < 0.0) vx_ = -vx_;
    }
}