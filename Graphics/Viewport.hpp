#pragma once
#include <SFML/System/Vector2.hpp>
#include <algorithm>
#include "../Game/Math/Constants.hpp"

struct WorldPoint {
    double x;
    double y;
};

class Viewport {
private:
    unsigned windowW_, windowH_;
    double scale_;

public:
    Viewport(unsigned windowW = 1280, unsigned windowH = 720): windowW_(windowW), windowH_(windowH),
          scale_(std::min(static_cast<double>(windowW_) / constants::WORLD_W, static_cast<double>(windowH_) / constants::WORLD_H)) {}

    sf::Vector2f world_to_screen(double wx, double wy) const {
        const float sx = static_cast<float>((wx - constants::WORLD_MIN_X) * scale_);
        const float sy = static_cast<float>((constants::WORLD_MAX_Y - wy) * scale_);
        return sf::Vector2f(sx, sy);
    }

    WorldPoint screen_to_world(float sx, float sy) const {
        const double wx = constants::WORLD_MIN_X + static_cast<double>(sx) / scale_;
        const double wy = constants::WORLD_MAX_Y - static_cast<double>(sy) / scale_;
        return {wx, wy};
    }

    float world_to_pixels(double len) const {
        return static_cast<float>(len * scale_);
    }

    unsigned windowW() const { return windowW_; }
    unsigned windowH() const { return windowH_; }
    double scale() const { return scale_; }
};