#include "Cannon.hpp"

#include <algorithm>

#include "../Math/Constants.hpp"
#include "../Math/Validation.hpp"

Cannon::Cannon() : angle_(DEFAULT_ANGLE), v0_(DEFAULT_V0) {}

Cannon::Cannon(double angle, double v0) : angle_(angle), v0_(v0) {
    require_in_range(angle, constants::MIN_ANGLE, constants::MAX_ANGLE, "Cannon angle");
    require_in_range(v0, constants::MIN_V0, constants::MAX_V0, "Cannon speed");
}

void Cannon::set_angle(double angle) {
    require_finite(angle, "Cannon angle");
    angle_ = std::clamp(angle, constants::MIN_ANGLE, constants::MAX_ANGLE);
}

void Cannon::set_speed(double v0) {
    require_finite(v0, "Cannon speed");
    v0_ = std::clamp(v0, constants::MIN_V0, constants::MAX_V0);
}

void Cannon::aim(double angle, double v0) {
    require_finite(angle, "Cannon angle");
    require_finite(v0, "Cannon speed");
    set_angle(angle);
    set_speed(v0);
}

double Cannon::angle() const { return angle_; }
double Cannon::v0() const { return v0_; }