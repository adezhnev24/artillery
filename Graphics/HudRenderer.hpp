#pragma once

#include <SFML/Graphics.hpp>
#include "../Game/Level.hpp"
#include "../Game/Projectiles/Ammo.hpp"
#include "BallColors.hpp"
#include "DrawUtils.hpp"
#include "RenderConstants.hpp"

class HudRenderer {
public:
    void draw(sf::RenderWindow& window, const Level& level) const {
        const Ammo& ammo = level.ammo();
        for (int i = 0; i < ammo.size(); ++i) {
            const float rad = (i == 0)
                ? render_constants::AMMO_ICON_RAD_PX
                : render_constants::AMMO_ICON_RAD_PX * render_constants::AMMO_INACTIVE_SCALE;
            const float x = render_constants::AMMO_ICON_POS_PX +
                            static_cast<float>(i) * render_constants::AMMO_ICON_STEP_PX;
            const sf::Vector2f pos{x, render_constants::AMMO_ICON_POS_PX};
            draw_circle(window, pos, rad, projectile_color(ammo.peek_at(i)), sf::Color::White, -2.f);
        }
    }
};