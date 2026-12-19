#include "SlingAim.hpp"

#include <algorithm>
#include <cmath>
#include "Math/Constants.hpp"
#include "Math/Validation.hpp"

SlingAim::SlingAim(double minPull, double maxPull, double maxV0)
    : minPull_(minPull), maxPull_(maxPull), k_(0.0) {
    require_positive(minPull, "Minimum pull distance");
    require_ordered(minPull, maxPull, "Minimum pull distance", "Maximum pull distance");
    require_positive(maxV0, "Maximum launch speed");
    k_ = maxV0 / maxPull_;
}

double SlingAim::min_pull() const { return minPull_; }
double SlingAim::max_pull() const { return maxPull_; }
double SlingAim::k() const { return k_; }

SlingResult SlingAim::compute(double anchorX, double anchorY, double mouseX, double mouseY) const {
    require_finite(anchorX, "Anchor X");
    require_finite(anchorY, "Anchor Y");
    require_finite(mouseX, "Mouse X");
    require_finite(mouseY, "Mouse Y");

    double pullX = mouseX - anchorX;
    double pullY = mouseY - anchorY;
    double length = std::hypot(pullX, pullY);

    if (length > maxPull_) {
        const double scale = maxPull_ / length;
        pullX *= scale;
        pullY *= scale;
        length = maxPull_;
    }

    const double handleX = anchorX + pullX;
    const double handleY = anchorY + pullY;

    if (length < minPull_) {
        return {0.0, 0.0, handleX, handleY, false};
    }

    // выстрел направлен противоположно оттягу (мышь тянут назад, как резинку рогатки)
    const double dx = anchorX - handleX;
    const double dy = anchorY - handleY;
    const double angle = std::atan2(dy, std::max(dx, 0.0)) * (180.0 / constants::PI);
    const double v0 = k_ * length;

    return {angle, v0, handleX, handleY, true};
}
