#pragma once
#include "Projectile.hpp"

class HeavyBall : public Projectile {
private:
    static constexpr double RADIUS_BIG = 0.6;

public:
    HeavyBall();
    BlockReaction react_to_material(Material mat) const override;
    BallType type() const override;
};