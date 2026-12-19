#include "LevelSpec.hpp"

#include <cstddef>
#include "../AD_lib/exceptions.hpp"

namespace {

const std::vector<LevelSpec>& all_levels() {
    static const std::vector<LevelSpec> levels = {
        // Уровень 1: парабола (степень 2)
        LevelSpec{
            {{-39.375, 6.125, -0.21875}, 10.0, 18.0},
            {
                {25.0, 0.0, 0.8, 2.2, Material::Stone}, // передний каменный щит
                {26.5, 0.0, 0.8, 3.2, Material::Stone}, // левая каменная стена
                {30.5, 0.0, 0.8, 3.2, Material::Wood},  // правая деревянная стена
                {26.3, 3.2, 5.2, 0.7, Material::Wood},  // деревянная крыша
            },
            {
                TargetSpec::stationary(20.5),
                TargetSpec::stationary(28.0),
                TargetSpec::patrolling(35.0, 3.0, 33.5, 41.5),
            },
            {
                BallType::Light,
                BallType::Heavy,
                BallType::Piercing,
                BallType::Light,
                BallType::Heavy,
                BallType::Piercing,
            }
        },

        // Уровень 2: кубический полином (степень 3)
        LevelSpec{
            {{35.84, -11.84, 1.24, -0.04}, 8.0, 16.0},
            {
                {22.0, 0.0, 1.0, 4.5, Material::Stone},
                {26.0, 0.0, 0.8, 3.5, Material::Wood},
            },
            {
                TargetSpec::stationary(27.5),
                TargetSpec::patrolling(31.0, 2.5, 30.0, 37.0),
            },
            {
                BallType::Heavy,
                BallType::Piercing,
                BallType::Light,
                BallType::Heavy,
            }
        },

        // Уровень 3: двугорбый полином (степень 4)
        LevelSpec{
            {{-3030.0, 623.2, -47.58, 1.6, -0.02}, 15.0, 25.0},
            {
                {28.0, 0.0, 1.0, 3.5, Material::Stone},
                {30.0, 0.0, 0.8, 3.0, Material::Wood},
                {33.8, 0.0, 0.8, 3.0, Material::Wood},
                {29.9, 3.0, 4.8, 0.8, Material::Stone},
            },
            {
                TargetSpec::patrolling(31.2, 2.0, 30.9, 33.7),
                TargetSpec::patrolling(36.5, -3.0, 35.0, 41.5),
            },
            {
                BallType::Piercing,
                BallType::Heavy,
                BallType::Piercing,
                BallType::Light,
                BallType::Heavy,
            }
        },
    };
    return levels;
}

} // namespace

int level_count() {
    return static_cast<int>(all_levels().size());
}

const LevelSpec& get_level_spec(int index) {
    const auto& levels = all_levels();
    if (index < 0 || index >= static_cast<int>(levels.size())) {
        throw Index_Out_Of_Range("Level index out of range!");
    }
    return levels[static_cast<std::size_t>(index)];
}
