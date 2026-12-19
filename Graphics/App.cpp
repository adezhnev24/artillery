#include "App.hpp"

#include <algorithm>
#include <string>

#include "../Game/LevelSpec.hpp"

App::App() {
    reset_level();
}

void App::reset_level() {
    aim_ = AimVisual{};
    aim_.maxPull = sling_.max_pull();
    aim_.minPull = sling_.min_pull();
    cannon_ = Cannon();
    lastStatus_.reset();

    level_ = build_level(get_level_spec(currentLevel_));
}

void App::select_level(int index) {
    if (index < 0 || index >= level_count()) return;
    currentLevel_ = index;
    reset_level();
}

void App::begin_aim(sf::Vector2f pos) {
    const WorldPoint p = vp_.screen_to_world(pos.x, pos.y);
    aim_.active = true;
    aim_.valid = false;
    aim_.anchorX = aim_.handleX = p.x;
    aim_.anchorY = aim_.handleY = p.y;
}

void App::update_aim(sf::Vector2f pos) {
    const WorldPoint m = vp_.screen_to_world(pos.x, pos.y);
    const SlingResult res = sling_.compute(aim_.anchorX, aim_.anchorY, m.x, m.y);

    aim_.handleX = res.handleX;
    aim_.handleY = res.handleY;
    aim_.valid = res.valid;
    if (res.valid) cannon_.aim(res.angle, res.v0);
}

void App::on_key_pressed(const sf::Event::KeyPressed& key) {
    if (key.code == sf::Keyboard::Key::Escape) {
        aim_.active = false;
    } else if (key.code == sf::Keyboard::Key::R) {
        reset_level();
    } else if (key.code >= sf::Keyboard::Key::Num1 && key.code <= sf::Keyboard::Key::Num9) {
        const int index = static_cast<int>(key.code) - static_cast<int>(sf::Keyboard::Key::Num1);
        select_level(index);
    }
}

void App::on_mouse_pressed(const sf::Event::MouseButtonPressed& press, const sf::RenderWindow& window) {
    if (press.button == sf::Mouse::Button::Left && level_->can_shoot()) {
        begin_aim(window.mapPixelToCoords(press.position));
    }
}

void App::on_mouse_moved(const sf::Event::MouseMoved& move, const sf::RenderWindow& window) {
    if (aim_.active) update_aim(window.mapPixelToCoords(move.position));
}

void App::on_mouse_released(const sf::Event::MouseButtonReleased& release, const sf::RenderWindow& window) {
    if (release.button == sf::Mouse::Button::Left && aim_.active) {
        update_aim(window.mapPixelToCoords(release.position));
        aim_.active = false;
        if (aim_.valid && level_->can_shoot()) {
            level_->shoot(cannon_.angle(), cannon_.v0());
        }
    }
}

void App::handle_events(sf::RenderWindow& window) {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        } else if (event->is<sf::Event::FocusLost>()) {
            aim_.active = false;
        } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            on_key_pressed(*key);
        } else if (const auto* press = event->getIf<sf::Event::MouseButtonPressed>()) {
            on_mouse_pressed(*press, window);
        } else if (const auto* move = event->getIf<sf::Event::MouseMoved>()) {
            on_mouse_moved(*move, window);
        } else if (const auto* release = event->getIf<sf::Event::MouseButtonReleased>()) {
            on_mouse_released(*release, window);
        }
    }
}

void App::update_title(sf::RenderWindow& window) {
    const LevelStatus status = level_->status();
    if (lastStatus_ == status) return;
    lastStatus_ = status;

    const std::string range = "1-" + std::to_string(level_count());
    const std::string prefix = "Artillery [Level " + std::to_string(currentLevel_ + 1) +
                               "/" + std::to_string(level_count()) + "] - ";

    if (status == LevelStatus::Won) {
        window.setTitle(prefix + "YOU WON! (R - restart, " + range + " - levels)");
    } else if (status == LevelStatus::Lost) {
        window.setTitle(prefix + "GAME OVER (R - restart, " + range + " - levels)");
    } else {
        window.setTitle(prefix + "hold LMB and pull back (Esc - cancel, R - restart, " + range + " - levels)");
    }
}

void App::run() {
    sf::RenderWindow window(sf::VideoMode({vp_.windowW(), vp_.windowH()}), "Artillery", sf::Style::Default);
    window.setFramerateLimit(60);

    sf::Clock clock;
    while (window.isOpen()) {
        const double dt = std::min(static_cast<double>(clock.restart().asSeconds()), MAX_FRAME_DT);
        cloudTime_ += dt;

        handle_events(window);
        level_->update(dt);
        update_title(window);

        window.clear(sf::Color(135, 206, 235));
        renderer_.draw(window, *level_, cannon_, aim_, vp_, cloudTime_);
        hud_.draw(window, *level_);
        window.display();
    }
}