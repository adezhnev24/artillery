#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <optional>

#include "AimVisual.hpp"
#include "HudRenderer.hpp"
#include "SceneRenderer.hpp"
#include "Viewport.hpp"

#include "../Game/Entities/Cannon.hpp"
#include "../Game/Level.hpp"
#include "../Game/SlingAim.hpp"

class App {
private:
    static constexpr double MAX_FRAME_DT = 0.05;
    Viewport vp_;
    SceneRenderer renderer_;
    SlingAim sling_{sling_constants::SLING_MIN_PULL, sling_constants::SLING_MAX_PULL, sling_constants::SLING_MAX_V0};
    Cannon cannon_;
    AimVisual aim_;
    std::unique_ptr<Level> level_;
    int currentLevel_ = 0;
    std::optional<LevelStatus> lastStatus_;
    HudRenderer hud_;
    double cloudTime_ = 0.0;

    void reset_level();
    void select_level(int index);
    void begin_aim(sf::Vector2f pos);
    void update_aim(sf::Vector2f pos);

    void on_key_pressed(const sf::Event::KeyPressed& key);
    void on_mouse_pressed(const sf::Event::MouseButtonPressed& press, const sf::RenderWindow& window);
    void on_mouse_moved(const sf::Event::MouseMoved& move, const sf::RenderWindow& window);
    void on_mouse_released(const sf::Event::MouseButtonReleased& release, const sf::RenderWindow& window);
    void handle_events(sf::RenderWindow& window);

    void update_title(sf::RenderWindow& window);

public:
    App();
    void run();
};