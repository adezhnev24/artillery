#pragma once

#include <SFML/Graphics/Color.hpp>
#include "../AD_lib/exceptions.hpp"
#include "../Game/Projectiles/BallType.hpp"
#include "../Game/Projectiles/Projectile.hpp"

inline sf::Color projectile_color(const Projectile* p) {
    if (p == nullptr) {
        throw Invalid_Argument("Cannot get color of nullptr projectile!");
    }

    switch (p->type()) {
        case BallType::Light: return sf::Color(20, 20, 200);
        case BallType::Heavy: return sf::Color(50, 50, 50);
        case BallType::Piercing: return sf::Color(200, 20, 20);
    }
    throw Invalid_Argument("Unknown BallType!");
}
