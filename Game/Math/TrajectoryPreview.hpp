#pragma once

#include <cmath>
#include <vector>

#include "Attenuation.hpp"
#include "Circle.hpp"
#include "Collision.hpp"
#include "Constants.hpp"
#include "Hill.hpp"
#include "Trajectory.hpp"

namespace preview_constants {
inline constexpr double PATH_STEP_X = 0.02; // мелкий шаг по x для измерения длины дуги (в единицах мира)
inline constexpr double DOT_SPACING = 0.6; // расстояние между точками по дуге (в единицах мира)
inline constexpr double FADE_START_S = 10.0; // s0: длина дуги со 100% яркостью (в единицах мира)
inline constexpr double FADE_MU = 0.20; // коэффициент затухания по закону Бугера
inline constexpr double FADE_CUTOFF = 0.05; // порог яркости, ниже которого точки не добавляются
} // namespace preview_constants

struct TrajectoryPoint {
    double x = 0.0;
    double y = 0.0;
    double brightness = 1.0;
};

inline std::vector<TrajectoryPoint> compute_trajectory_preview(
    double startX, double startY, double angle, double v0, double g,
    double ballRad, const Hill& hill) {

    const Trajectory traj(startX, startY, angle, v0, g);
    std::vector<TrajectoryPoint> points;

    double prevX = traj.x0();
    double prevY = traj.y(prevX);
    double totalS = 0.0;
    double passed = 0.0;

    for (int i = 1;; ++i) {
        const double x = traj.x0() + i * preview_constants::PATH_STEP_X;
        const double y = traj.y(x);

        if (x > constants::WORLD_MAX_X || y - ballRad < 0.0) break;
        if (ball_touches_hill(Circle(x, y, ballRad), hill)) break;

        const double ds = std::hypot(x - prevX, y - prevY);
        totalS += ds;
        passed += ds;

        if (passed >= preview_constants::DOT_SPACING) {
            passed -= preview_constants::DOT_SPACING;

            const double brightness = bouguer_attenuation(
                totalS, preview_constants::FADE_START_S, preview_constants::FADE_MU);
            if (brightness < preview_constants::FADE_CUTOFF) break;

            points.push_back({x, y, brightness});
        }
        prevX = x;
        prevY = y;
    }

    return points;
}