#include "LevelSpec.hpp"

#include "../AD_lib/exceptions.hpp"
#include "../AD_lib/polynom.hpp"
#include "Entities/Block.hpp"
#include "Entities/Target.hpp"
#include "Math/Constants.hpp"
#include "Math/Hill.hpp"
#include "Math/Rectangle.hpp"
#include "Math/Validation.hpp"
#include "Projectiles/HeavyBall.hpp"
#include "Projectiles/LightBall.hpp"
#include "Projectiles/PiercingBall.hpp"

namespace {

constexpr int HILL_VALIDATION_SAMPLES = 100;
constexpr double HILL_GROUND_EPS = 1e-6;

std::unique_ptr<Projectile> make_projectile(BallType type) {
    switch (type) {
        case BallType::Light: return std::make_unique<LightBall>();
        case BallType::Heavy: return std::make_unique<HeavyBall>();
        case BallType::Piercing: return std::make_unique<PiercingBall>();
    }
    throw Invalid_Argument("Unknown BallType!");
}

void require_rect_in_world(const Rectangle& r, const char* prefix) {
    require_in_range(r.x(), constants::WORLD_MIN_X, constants::WORLD_MAX_X, prefix);
    require_in_range(r.right(), constants::WORLD_MIN_X, constants::WORLD_MAX_X, prefix);
    require_in_range(r.y(), 0.0, constants::WORLD_MAX_Y, prefix);
    require_in_range(r.top(), 0.0, constants::WORLD_MAX_Y, prefix);
}

Hill build_validated_hill(const HillSpec& spec) {
    if (spec.coeffs.empty()) {
        throw Invalid_Argument("Hill polynomial must have at least one coefficient!");
    }
    for (double c : spec.coeffs) {
        require_finite(c, "Hill polynomial coefficient");
    }

    require_ordered(constants::DEFAULT_CANNON_X, spec.a, "Cannon x", "Hill left boundary a");
    require_in_range(spec.a, constants::WORLD_MIN_X, constants::WORLD_MAX_X, "Hill left boundary a");
    require_in_range(spec.b, constants::WORLD_MIN_X, constants::WORLD_MAX_X, "Hill right boundary b");

    const Hill hill(Polynomial(spec.coeffs), spec.a, spec.b);

    const double step = (hill.b() - hill.a()) / HILL_VALIDATION_SAMPLES;
    for (int i = 0; i <= HILL_VALIDATION_SAMPLES; ++i) {
        const double x = (i == HILL_VALIDATION_SAMPLES) ? hill.b() : hill.a() + i * step;
        require_in_range(hill.y(x), -HILL_GROUND_EPS, constants::WORLD_MAX_Y, "Hill height");
    }
    return hill;
}

void populate_blocks(Level& level, const std::vector<BlockSpec>& specs) {
    for (const BlockSpec& bs : specs) {
        const Rectangle r(bs.x, bs.y, bs.w, bs.h);
        require_rect_in_world(r, "Block boundary");
        level.add_block(Block(r, bs.material));
    }
}

void populate_targets(Level& level, const std::vector<TargetSpec>& specs) {
    for (const TargetSpec& ts : specs) {
        const Rectangle r(ts.x, ts.y, ts.w, ts.h);
        const Target t(r, ts.vx, ts.minX, ts.maxX);
        require_rect_in_world(r, "Target boundary");
        require_in_range(t.minX(), constants::WORLD_MIN_X, constants::WORLD_MAX_X, "Target minX");
        require_in_range(t.maxX(), constants::WORLD_MIN_X, constants::WORLD_MAX_X, "Target maxX");
        level.add_target(t);
    }
}

void populate_ammo(Level& level, const std::vector<BallType>& ammoSpec) {
    for (auto it = ammoSpec.rbegin(); it != ammoSpec.rend(); ++it) {
        level.load_ammo(make_projectile(*it));
    }
}

} // namespace

std::unique_ptr<Level> build_level(const LevelSpec& spec) {
    if (spec.ammo.empty()) {
        throw Invalid_Argument("Level must have at least one projectile!");
    }
    if (spec.targets.empty()) {
        throw Invalid_Argument("Level must have at least one target!");
    }

    const Hill hill = build_validated_hill(spec.hill);

    auto level = std::make_unique<Level>(
        static_cast<int>(spec.ammo.size()),
        constants::DEFAULT_GRAVITY,
        constants::DEFAULT_CANNON_X,
        constants::DEFAULT_CANNON_Y,
        hill
    );

    populate_blocks(*level, spec.blocks);
    populate_targets(*level, spec.targets);
    populate_ammo(*level, spec.ammo);

    return level;
}
