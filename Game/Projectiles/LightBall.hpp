#pragma once
#include "Projectile.hpp"

class LightBall : public Projectile {
private:
    static constexpr double RADIUS_SMALL = 0.3;

public:
    LightBall();
    BlockReaction react_to_material(Material mat) const override;
    BallType type() const override;
};