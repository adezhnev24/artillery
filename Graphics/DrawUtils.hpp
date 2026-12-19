#pragma once

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cstddef>

inline void draw_circle(sf::RenderWindow& window, sf::Vector2f center, float radius,
                        sf::Color fill, sf::Color outline, float outlineThickness) {
    sf::CircleShape circle(radius);
    const std::size_t points = static_cast<std::size_t>(30.f + std::max(0.f, radius) * 0.5f);
    circle.setPointCount(points);
    circle.setOrigin({radius, radius});
    circle.setPosition(center);
    circle.setFillColor(fill);
    circle.setOutlineThickness(outlineThickness);
    circle.setOutlineColor(outline);
    window.draw(circle);
}