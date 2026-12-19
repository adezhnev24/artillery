#include "Level.hpp"

#include <algorithm>
#include <utility>

#include "../AD_lib/exceptions.hpp"
#include "Math/Collision.hpp"
#include "Math/Trajectory.hpp"
#include "Math/Validation.hpp"

namespace {

template <typename T>
T* find_leftest_hit(std::vector<T>& items, const Circle& ball) {
    T* leftest = nullptr;
    for (T& it : items) {
        if (it.is_alive() && intersect_circ_rect(ball, it.rect())) {
            if (leftest == nullptr || it.rect().x() < leftest->rect().x()) {
                leftest = &it;
            }
        }
    }
    return leftest;
}

} // namespace

Level::Level(int ammoCapacity, double g, double x0, double y0, const Hill& hill)
    : ammo_(ammoCapacity), hill_(hill), g_(g), x0_(x0), y0_(y0) {
    require_positive(g, "Gravity g");
    require_finite(x0, "Start coordinate x0");
    require_finite(y0, "Start coordinate y0");
    require_ordered(x0, hill_.a(), "Start coordinate x0", "Hill left boundary a");
}

Level::~Level() = default;

void Level::explode(double cx, double cy) {
    explosions_.emplace_back(cx, cy, EXPLOSION_RADIUS, EXPLOSION_LIFETIME);
    const Circle& area = explosions_.back().area();
    for (Target& t : targets_) {
        if (t.is_alive() && intersect_circ_rect(area, t.rect())) {
            t.kill();
        }
    }
}

void Level::detonate_flying(double cx, double cy) {
    destroy_flying();
    explode(cx, cy);
}

void Level::destroy_flying() {
    flying_.reset();
}

void Level::move_entities(double step) {
    if (flying_ != nullptr) {
        flying_->update(step);
    }
    for (Target& t : targets_) t.update(step);
    for (Explosion& e : explosions_) e.update(step);
}

void Level::resolve_object_collisions() {
    if (flying_ == nullptr) return;

    const Circle& ball = flying_->ball();
    const double cx = ball.cx();
    const double cy = ball.cy();

    Block* hitBlock = find_leftest_hit(blocks_, ball);
    Target* hitTarget = find_leftest_hit(targets_, ball);

    if (hitBlock != nullptr && (hitTarget == nullptr || hitBlock->rect().x() <= hitTarget->rect().x())) {
        const BlockReaction reaction = flying_->react_to_material(hitBlock->material());

        if (reaction.blockDestroyed) hitBlock->destroy();
        if (reaction.ballDestroyed) destroy_flying();
        else if (hitTarget != nullptr) detonate_flying(cx, cy);
    } else if (hitTarget != nullptr) {
        detonate_flying(cx, cy);
    }
}

void Level::resolve_relief_collisions() {
    if (flying_ == nullptr) return;

    const Circle& ball = flying_->ball();
    const double cx = ball.cx();
    const double cy = ball.cy();
    const double rad = ball.rad();

    if (ball_touches_hill(ball, hill_)) detonate_flying(cx, cy);
    else if (cy - rad < 0.0) detonate_flying(cx, 0.0);
}

void Level::clean_explosions() {
    explosions_.erase(
        std::remove_if(explosions_.begin(), explosions_.end(),
                       [](const Explosion& e) { return !e.is_alive(); }),
        explosions_.end()
    );
}

void Level::add_block(const Block& b) { blocks_.push_back(b); }
void Level::add_target(const Target& t) { targets_.push_back(t); }

void Level::load_ammo(std::unique_ptr<Projectile> p) {
    if (!p) throw Invalid_Argument("Cannot load nullptr projectile into ammo!");
    if (p->is_launched()) throw Domain_Error("Cannot load already launched projectile into ammo!");
    ammo_.load(std::move(p));
}

void Level::shoot(double angleDeg, double v0) {
    if (flying_ != nullptr) throw Domain_Error("Cannot shoot while another projectile is still in flight!");
    if (status() == LevelStatus::Won) throw Domain_Error("Cannot shoot after level is won!");
    if (ammo_.is_empty()) throw Underflow_Error("Cannot shoot with empty ammo!");

    Trajectory traj(x0_, y0_, angleDeg, v0, g_);
    std::unique_ptr<Projectile> p = ammo_.next();
    p->launch(traj);
    flying_ = std::move(p);
}

bool Level::can_shoot() const {
    return status() == LevelStatus::Playing && flying_ == nullptr && !ammo_.is_empty();
}

const Hill& Level::hill() const { return hill_; }
const std::vector<Block>& Level::blocks() const { return blocks_; }
const std::vector<Target>& Level::targets() const { return targets_; }
const std::vector<Explosion>& Level::explosions() const { return explosions_; }
const Projectile* Level::flying() const { return flying_.get(); }
const Ammo& Level::ammo() const { return ammo_; }

double Level::g() const { return g_; }
double Level::start_x() const { return x0_; }
double Level::start_y() const { return y0_; }

LevelStatus Level::status() const {
    if (targets_.empty()) return LevelStatus::Playing;

    const bool allDead = std::all_of(targets_.begin(), targets_.end(),
                                     [](const Target& t) { return !t.is_alive(); });
    if (allDead) return LevelStatus::Won;
    if (ammo_.is_empty() && flying_ == nullptr && explosions_.empty()) return LevelStatus::Lost;

    return LevelStatus::Playing;
}

void Level::update(double dt) {
    require_non_negative(dt, "Time step dt");

    double remainder = dt;
    while (remainder > 0.0) {
        const double step = std::min(remainder, MAX_STEP);

        move_entities(step);
        resolve_object_collisions();
        resolve_relief_collisions();
        clean_explosions();

        remainder -= step;
    }
}
