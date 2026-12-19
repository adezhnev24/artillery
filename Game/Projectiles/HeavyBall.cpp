#include "HeavyBall.hpp"

HeavyBall::HeavyBall() : Projectile(RADIUS_BIG) {}

BlockReaction HeavyBall::react_to_material(Material mat) const {
    if (mat == Material::Wood) return BREAK_AND_PASS;
    return BOUNCE_AND_DESTROY;
}

BallType HeavyBall::type() const { return BallType::Heavy; }
