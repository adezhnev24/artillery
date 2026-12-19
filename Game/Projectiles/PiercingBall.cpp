#include "PiercingBall.hpp"

PiercingBall::PiercingBall() : Projectile(RADIUS_PIER) {}

BlockReaction PiercingBall::react_to_material(Material) const { return BREAK_AND_PASS; }

BallType PiercingBall::type() const { return BallType::Piercing; }
