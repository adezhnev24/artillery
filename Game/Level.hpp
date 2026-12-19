#pragma once
#include <vector>
#include <memory>
#include "Math/Hill.hpp"
#include "Entities/Block.hpp"
#include "Entities/Target.hpp"
#include "Entities/Explosion.hpp"
#include "Projectiles/Projectile.hpp"
#include "Projectiles/Ammo.hpp"

enum class LevelStatus {
    Playing,
    Won,
    Lost
};

class Level {
private:
    // эффективная толщина препятствия (w + 2r) составляет минимум 0.6 единицы мира,
    // а при максимальной скорости v0 = 40 путь за подшаг MAX_STEP равен 0.2 — туннелирование невозможно
    static constexpr double MAX_STEP = 0.005;
    static constexpr double EXPLOSION_RADIUS = 1.5;
    static constexpr double EXPLOSION_LIFETIME = 0.5;

    Ammo ammo_;
    Hill hill_;
    std::vector<Block> blocks_;
    std::vector<Target> targets_;
    std::vector<Explosion> explosions_;
    std::unique_ptr<Projectile> flying_;
    double g_, x0_, y0_;

    void explode(double cx, double cy);
    void detonate_flying(double cx, double cy);
    void destroy_flying();

    void move_entities(double step);
    void resolve_object_collisions();
    void resolve_relief_collisions();
    void clean_explosions();

public:
    Level(int ammoCapacity, double g, double x0, double y0, const Hill& hill);

    Level(const Level&) = delete;
    Level& operator=(const Level&) = delete;
    Level(Level&&) = delete;
    Level& operator=(Level&&) = delete;

    ~Level();

    void add_block(const Block& b);
    void add_target(const Target& t);
    void load_ammo(std::unique_ptr<Projectile> p);

    void shoot(double angleDeg, double v0);
    bool can_shoot() const;

    const Hill& hill() const;
    const std::vector<Block>& blocks() const;
    const std::vector<Target>& targets() const;
    const std::vector<Explosion>& explosions() const;
    const Projectile* flying() const;
    const Ammo& ammo() const;

    double g() const;
    double start_x() const;
    double start_y() const;

    LevelStatus status() const;

    void update(double dt);
};
