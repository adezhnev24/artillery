#pragma once
#include "Projectile.hpp"

class PiercingBall : public Projectile {
private:
    static constexpr double RADIUS_PIER = 0.4;

public:
    PiercingBall();
    BlockReaction react_to_material(Material mat) const override;
    BallType type() const override;
};