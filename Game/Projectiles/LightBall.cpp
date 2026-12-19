#include "LightBall.hpp"

LightBall::LightBall() : Projectile(RADIUS_SMALL) {}

BlockReaction LightBall::react_to_material(Material mat) const {
    if (mat == Material::Wood) return BREAK_AND_DESTROY;
    return BOUNCE_AND_DESTROY;
}

BallType LightBall::type() const { return BallType::Light; }
