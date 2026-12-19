#pragma once

#include <memory>
#include <vector>

#include "Entities/Material.hpp"
#include "Level.hpp"
#include "Projectiles/BallType.hpp"

struct HillSpec {
    std::vector<double> coeffs; // c0 + c1*x + c2*x^2 + ...
    double a, b;
};

struct BlockSpec {
    double x, y, w, h;
    Material material;
};

struct TargetSpec {
    static constexpr double DEFAULT_W = 1.5;
    static constexpr double DEFAULT_H = 0.95;

    double x, y, w, h, vx, minX, maxX;

    // Для неподвижной цели границы патрулирования [minX, maxX] совпадают с её собственным отрезком [x, x + w],
    // чтобы не плодить отдельный тип или флаги при нулевой скорости vx = 0.
    static TargetSpec stationary(double x, double y = 0.0,
                                 double w = DEFAULT_W, double h = DEFAULT_H) {
        return {x, y, w, h, 0.0, x, x + w};
    }

    static TargetSpec patrolling(double x, double vx, double minX, double maxX,
                                 double y = 0.0, double w = DEFAULT_W, double h = DEFAULT_H) {
        return {x, y, w, h, vx, minX, maxX};
    }
};

struct LevelSpec {
    HillSpec hill;
    std::vector<BlockSpec> blocks;
    std::vector<TargetSpec> targets;
    std::vector<BallType> ammo; // в порядке выстрелов: ammo[0] вылетит первым
};

std::unique_ptr<Level> build_level(const LevelSpec& spec);

int level_count();
const LevelSpec& get_level_spec(int index);
