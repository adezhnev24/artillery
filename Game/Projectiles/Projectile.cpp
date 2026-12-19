#include "Projectile.hpp"

#include "../../AD_lib/exceptions.hpp"
#include "../Math/Validation.hpp"

Projectile::Projectile(double rad) : traj_(std::nullopt), ball_(0.0, 0.0, rad) {}
Projectile::~Projectile() = default;

const Circle& Projectile::ball() const { return ball_; }
bool Projectile::is_launched() const { return traj_.has_value(); }

void Projectile::launch(const Trajectory& traj) {
    if (is_launched()) throw Domain_Error("Projectile has already been launched!");
    traj_ = traj;
    const double dx = traj_->x0() - ball_.cx();
    const double dy = traj_->y0() - ball_.cy();

    ball_.moveBy(dx, dy);
}

void Projectile::update(double dt) {
    require_non_negative(dt, "Time step dt");
    if (!is_launched()) throw Domain_Error("Cannot update projectile before launch!");

    const double dx = traj_->vx() * dt;
    const double nextX = ball_.cx() + dx;
    const double nextY = traj_->y(nextX);
    const double dy = nextY - ball_.cy();

    ball_.moveBy(dx, dy);
}