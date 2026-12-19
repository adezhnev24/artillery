#include "Collision.hpp"
#include <algorithm>

namespace {
// число точек равномерной выборки вдоль дуги холма под шаром
constexpr int HILL_CURVE_SAMPLES = 10;
} // namespace

bool intersect_circ_rect(const Circle& circ, const Rectangle& rect) {
    const double closestX = std::clamp(circ.cx(), rect.x(), rect.right());
    const double closestY = std::clamp(circ.cy(), rect.y(), rect.top());

    const double dx = circ.cx() - closestX;
    const double dy = circ.cy() - closestY;

    return (dx * dx + dy * dy) <= (circ.rad() * circ.rad());
}

// проверяет пересечение шара с дугой-проекцией холма на отрезке [a, b], касание поверхности считается попаданием
bool ball_touches_hill(const Circle& ball, const Hill& hill) {
    const double cx = ball.cx();
    const double cy = ball.cy();
    const double rad = ball.rad();

    if (cx + rad < hill.a() || cx - rad > hill.b()) {
        return false;
    }

    if (cx >= hill.a() && cx <= hill.b() && cy <= hill.y(cx)) {
        return true;
    }

    const double lo = std::max(hill.a(), cx - rad);
    const double hi = std::min(hill.b(), cx + rad);
    const double radSq = rad * rad;

    for (int i = 0; i <= HILL_CURVE_SAMPLES; ++i) {
        const double x = lo + (hi - lo) * static_cast<double>(i) / HILL_CURVE_SAMPLES;
        const double dx = x - cx;
        const double dy = hill.y(x) - cy;
        if (dx * dx + dy * dy <= radSq) {
            return true;
        }
    }

    return false;
}
