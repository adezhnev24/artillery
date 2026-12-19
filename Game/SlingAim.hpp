#pragma once

#include "Math/Constants.hpp"

namespace sling_constants {
inline constexpr double SLING_MIN_PULL = 0.6; // минимальный оттяг, короче — мёртвая зона (в единицах мира)
inline constexpr double SLING_MAX_PULL = 4.0; // максимальный радиус оттяга резинки (в единицах мира)
inline constexpr double SLING_MAX_V0 = 24.0;  // скорость при максимальном оттяге (в единицах мира в секунду)

static_assert(SLING_MIN_PULL > 0.0 && SLING_MIN_PULL < SLING_MAX_PULL,
              "SLING_MIN_PULL must be positive and strictly less than SLING_MAX_PULL");
static_assert(SLING_MAX_V0 >= constants::MIN_V0 && SLING_MAX_V0 <= constants::MAX_V0,
              "SLING_MAX_V0 must stay within cannon [MIN_V0, MAX_V0]");
} // namespace sling_constants

struct SlingResult {
    double angle = 0.0;   // в градусах
    double v0 = 0.0;
    double handleX = 0.0; // положение резинки после обрезки по maxPull
    double handleY = 0.0;
    bool valid = false;   // при valid == false поля angle и v0 не использовать
};

class SlingAim {
private:
    double minPull_;
    double maxPull_;
    double k_;

public:
    SlingAim(double minPull, double maxPull, double maxV0);

    double min_pull() const;
    double max_pull() const;
    double k() const;

    SlingResult compute(double anchorX, double anchorY, double mouseX, double mouseY) const;
};
