#pragma once

#include <SFML/Graphics.hpp>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>

#include "AimVisual.hpp"
#include "AssetsData.hpp"
#include "BallColors.hpp"
#include "DrawUtils.hpp"
#include "RenderConstants.hpp"
#include "Viewport.hpp"

#include "../Game/Entities/Block.hpp"
#include "../Game/Entities/Cannon.hpp"
#include "../Game/Entities/Explosion.hpp"
#include "../Game/Entities/Material.hpp"
#include "../Game/Entities/Target.hpp"
#include "../Game/Level.hpp"
#include "../Game/Math/Hill.hpp"
#include "../Game/Math/Rectangle.hpp"
#include "../Game/Math/TrajectoryPreview.hpp"
#include "../Game/Projectiles/Ammo.hpp"
#include "../Game/Projectiles/Projectile.hpp"

class SceneRenderer {
private:
    struct Cloud {
        float xNorm; // стартовая позиция по ширине [0, 1]
        float yNorm; // высота по экрану [0, 0.45]
        float scale; // масштаб спрайта
        float speed; // скорость в долях ширины экрана в секунду
    };

    static constexpr std::array<Cloud, 4> CLOUDS = {{
        {0.10f, 0.14f, 0.55f, 0.012f},
        {0.42f, 0.22f, 0.42f, 0.008f},
        {0.72f, 0.11f, 0.68f, 0.015f},
        {0.92f, 0.27f, 0.36f, 0.006f},
    }};

    sf::Texture groundTex_, woodTex_, stoneTex_, hillTex_, cartTex_,
        cannonBaseTex_, cannonBarrelTex_, explosionTex_, cloudTex_;

    template <std::size_t N>
    static void load_texture(sf::Texture& texture, const std::uint8_t (&data)[N],
                             const char* name, bool repeated) {
        if (!texture.loadFromMemory(data, N)) {
            throw std::runtime_error(std::string("Failed to load embedded texture: ") + name);
        }
        texture.setRepeated(repeated);
        texture.setSmooth(!repeated);
    }

    void draw_clouds(sf::RenderWindow& window, const Viewport& vp, double cloudTime) const {
        const sf::Vector2u texSize = cloudTex_.getSize();
        if (texSize.x == 0 || texSize.y == 0) return;

        const float w = static_cast<float>(vp.windowW());
        const float h = static_cast<float>(vp.windowH());

        for (const Cloud& c : CLOUDS) {
            const float drawW = static_cast<float>(texSize.x) * c.scale;
            const float margin = drawW * 0.5f;
            const float span = w + drawW;

            const float rawX = std::fmod(c.xNorm * w + static_cast<float>(cloudTime) * c.speed * w, span);
            const float cx = (rawX < 0.f ? rawX + span : rawX) - margin;
            const float cy = c.yNorm * h;

            sf::Sprite sprite(cloudTex_);
            sprite.setOrigin({static_cast<float>(texSize.x) * 0.5f, static_cast<float>(texSize.y) * 0.5f});
            sprite.setScale({c.scale, c.scale});
            sprite.setPosition({cx, cy});
            sprite.setColor(sf::Color(255, 255, 255, 235));
            window.draw(sprite);
        }
    }

    void draw_ground(sf::RenderWindow& window, const Viewport& vp) const {
        const float groundY = vp.world_to_screen(0.0, 0.0).y;
        const float groundW = static_cast<float>(vp.windowW());
        const float groundH = static_cast<float>(vp.windowH()) - groundY;

        const float texH = static_cast<float>(groundTex_.getSize().y);
        const int rectW = static_cast<int>(groundW * texH / groundH);

        sf::RectangleShape ground({groundW, groundH});
        ground.setPosition({0.f, groundY});
        ground.setTexture(&groundTex_);
        ground.setTextureRect(sf::IntRect({0, 0}, {rectW, static_cast<int>(texH)}));
        window.draw(ground);
    }

    void draw_hill(sf::RenderWindow& window, const Level& level, const Viewport& vp) const {
        const Hill& hill = level.hill();
        const double dx = (hill.b() - hill.a()) / render_constants::HILL_STEPS;
        sf::VertexArray strip(sf::PrimitiveType::TriangleStrip);

        for (int i = 0; i <= render_constants::HILL_STEPS; ++i) {
            const double wx = (i == render_constants::HILL_STEPS) ? hill.b() : (hill.a() + i * dx);
            const sf::Vector2f top = vp.world_to_screen(wx, hill.y(wx));
            const sf::Vector2f bottom = vp.world_to_screen(wx, 0.0);
            strip.append(sf::Vertex{top, sf::Color::White, top});
            strip.append(sf::Vertex{bottom, sf::Color::White, bottom});
        }

        window.draw(strip, &hillTex_);
    }

    void draw_blocks(sf::RenderWindow& window, const Level& level, const Viewport& vp) const {
        for (const Block& block : level.blocks()) {
            if (!block.is_alive()) continue;

            const Rectangle& r = block.rect();
            const float w = vp.world_to_pixels(r.w());
            const float h = vp.world_to_pixels(r.h());

            sf::RectangleShape shape({w, h});
            shape.setPosition(vp.world_to_screen(r.x(), r.top()));
            shape.setTexture(block.material() == Material::Wood ? &woodTex_ : &stoneTex_);
            shape.setTextureRect(sf::IntRect({0, 0}, {static_cast<int>(w), static_cast<int>(h)}));
            shape.setOutlineThickness(-1.f);
            shape.setOutlineColor(sf::Color(40, 30, 20, 140));
            window.draw(shape);
        }
    }

    void draw_targets(sf::RenderWindow& window, const Level& level, const Viewport& vp) const {
        for (const Target& target : level.targets()) {
            if (!target.is_alive()) continue;

            const Rectangle& r = target.rect();

            if (target.vx() != 0.0) { // рельса под движущейся целью
                const sf::Vector2f left = vp.world_to_screen(target.minX(), r.y());
                const sf::Vector2f right = vp.world_to_screen(target.maxX(), r.y());

                sf::RectangleShape rail({right.x - left.x, render_constants::RAIL_HEIGHT_PX});
                rail.setPosition({left.x, left.y - render_constants::RAIL_HEIGHT_PX * 0.5f});
                rail.setFillColor(sf::Color(70, 70, 70));
                window.draw(rail);
            }

            sf::RectangleShape shape({vp.world_to_pixels(r.w()), vp.world_to_pixels(r.h())});
            shape.setPosition(vp.world_to_screen(r.x(), r.top()));
            shape.setTexture(&cartTex_);
            window.draw(shape);
        }
    }

    void draw_trajectory(sf::RenderWindow& window, const Level& level, const Cannon& cannon, const Viewport& vp) const {
        if (level.ammo().is_empty()) return;

        const double rad = level.ammo().peek()->ball().rad();
        const auto points = compute_trajectory_preview(
            level.start_x(), level.start_y(), cannon.angle(), cannon.v0(),
            level.g(), rad, level.hill());

        for (const TrajectoryPoint& pt : points) {
            const auto alpha = static_cast<std::uint8_t>(255.0 * pt.brightness);
            draw_circle(window, vp.world_to_screen(pt.x, pt.y), render_constants::DOT_RADIUS_PX,
                        sf::Color(255, 255, 255, alpha), sf::Color(30, 30, 35, alpha), -1.f);
        }
    }

    void draw_cannon(sf::RenderWindow& window, const Level& level, const Cannon& cannon, const Viewport& vp) const {
        const sf::Vector2f pivot = vp.world_to_screen(level.start_x(), level.start_y());
        const sf::Vector2f ground = vp.world_to_screen(level.start_x(), 0.0);

        const sf::Vector2u baseSize = cannonBaseTex_.getSize();
        const float baseW = vp.world_to_pixels(render_constants::CANNON_BASE_WORLD_W);
        const float baseH = baseW * static_cast<float>(baseSize.y) / static_cast<float>(baseSize.x);

        const sf::Vector2u barrelSize = cannonBarrelTex_.getSize();
        const float barrelW = vp.world_to_pixels(render_constants::CANNON_BARREL_WORLD_W);
        const float barrelH = barrelW * static_cast<float>(barrelSize.y) / static_cast<float>(barrelSize.x);

        sf::RectangleShape barrel({barrelW, barrelH});
        barrel.setTexture(&cannonBarrelTex_);
        barrel.setOrigin({barrelW * render_constants::BARREL_ORIGIN_X, barrelH * render_constants::BARREL_ORIGIN_Y});
        barrel.setPosition(pivot);
        barrel.setRotation(sf::degrees(-static_cast<float>(cannon.angle())));

        sf::RectangleShape base({baseW, baseH});
        base.setTexture(&cannonBaseTex_);
        base.setOrigin({baseW * render_constants::BASE_ORIGIN_X, baseH});
        base.setPosition(ground);

        window.draw(barrel);
        window.draw(base);
    }

    void draw_aim(sf::RenderWindow& window, const AimVisual& aim, const Viewport& vp) const {
        if (!aim.active) return;

        const sf::Vector2f anchor = vp.world_to_screen(aim.anchorX, aim.anchorY);
        const sf::Vector2f handle = vp.world_to_screen(aim.handleX, aim.handleY);
        const sf::Color color = aim.valid ? sf::Color(40, 200, 40) : sf::Color(220, 40, 40);

        // внешнее кольцо: предел оттяга; внутреннее: мёртвая зона
        draw_circle(window, anchor, vp.world_to_pixels(aim.maxPull),
                    sf::Color::Transparent, sf::Color(255, 255, 255, 110), -1.5f);
        draw_circle(window, anchor, vp.world_to_pixels(aim.minPull),
                    sf::Color(255, 255, 255, 40), sf::Color(255, 255, 255, 140), -1.f);

        const sf::Vertex band[] = {{anchor, color}, {handle, color}};
        window.draw(band, 2, sf::PrimitiveType::Lines);

        draw_circle(window, handle, render_constants::HANDLE_RAD_PX, color, sf::Color(30, 30, 35), -1.5f);
    }

    void draw_flying(sf::RenderWindow& window, const Level& level, const Viewport& vp) const {
        const Projectile* flying = level.flying();
        if (flying != nullptr) {
            const Circle& ball = flying->ball();
            draw_circle(window, vp.world_to_screen(ball.cx(), ball.cy()), vp.world_to_pixels(ball.rad()),
                        projectile_color(flying), sf::Color(20, 20, 25), -2.f);
        }
    }

    void draw_explosions(sf::RenderWindow& window, const Level& level, const Viewport& vp) const {
        for (const Explosion& expl : level.explosions()) {
            if (!expl.is_alive()) continue;

            const float life = static_cast<float>(expl.remaining_ratio()); // 1 -> 0
            const float scale = 1.f - (1.f - render_constants::EXPLOSION_MIN_SCALE) * life;
            const float diameter = vp.world_to_pixels(expl.area().rad() * 2.0) * scale;

            sf::RectangleShape shape({diameter, diameter});
            shape.setOrigin({diameter * 0.5f, diameter * 0.5f});
            shape.setPosition(vp.world_to_screen(expl.area().cx(), expl.area().cy()));
            shape.setTexture(&explosionTex_);
            shape.setFillColor(sf::Color(255, 255, 255, static_cast<std::uint8_t>(255.f * life)));
            window.draw(shape);
        }
    }

public:
    SceneRenderer() {
        load_texture(cloudTex_, ASSET_cloud, "cloud", false);
        load_texture(groundTex_, ASSET_ground, "ground", true);
        load_texture(woodTex_, ASSET_wood, "wood", true);
        load_texture(stoneTex_, ASSET_stone, "stone", true);
        load_texture(hillTex_, ASSET_hill_grass, "hill_grass", true);
        load_texture(cartTex_, ASSET_cart, "cart", false);
        load_texture(cannonBaseTex_, ASSET_cannon_base, "cannon_base", false);
        load_texture(cannonBarrelTex_, ASSET_cannon_barrel, "cannon_barrel", false);
        load_texture(explosionTex_, ASSET_explosion, "explosion", false);
    }

    void draw(sf::RenderWindow& window, const Level& level, const Cannon& cannon,
              const AimVisual& aim, const Viewport& vp, double cloudTime) const {
        draw_clouds(window, vp, cloudTime);
        draw_ground(window, vp);
        draw_hill(window, level, vp);
        draw_blocks(window, level, vp);
        draw_targets(window, level, vp);
        if (aim.active && aim.valid) draw_trajectory(window, level, cannon, vp);
        draw_cannon(window, level, cannon, vp);
        draw_aim(window, aim, vp);
        draw_flying(window, level, vp);
        draw_explosions(window, level, vp);
    }
};