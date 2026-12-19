#include "Trajectory.hpp"

#include <cmath>
#include <vector>

#include "Constants.hpp"
#include "Validation.hpp"

// y(x) = y0 + tg(a)*(x - x0) - k*(x - x0)^2, где k = g / (2 * v0^2 * cos^2(a))
Trajectory::Trajectory(double x0, double y0, double angle_deg, double v0, double g) : x0_(x0), y0_(y0) 
{
    require_finite(x0, "Start coordinate x0");
    require_finite(y0, "Start coordinate y0");
    require_in_range(angle_deg, constants::MIN_ANGLE, constants::MAX_ANGLE, "Launch angle");
    require_positive(v0, "Initial velocity v0");
    require_positive(g, "Gravity g");

    const double angle = angle_deg * constants::PI / 180.0;
    const double cos_a = std::cos(angle);
    const double tan_a = std::tan(angle);
    const double k = g / (2.0 * v0 * v0 * cos_a * cos_a);

    const double a0 = y0 - x0 * tan_a - x0 * x0 * k;
    const double a1 = tan_a + 2.0 * k * x0;
    const double a2 = -k;

    vx_ = v0 * cos_a;
    p_ = Polynomial(std::vector<double>{a0, a1, a2});
}

double Trajectory::y(double x) const { return p_(x); }
double Trajectory::x0() const { return x0_; }
double Trajectory::y0() const { return y0_; }
double Trajectory::vx() const { return vx_; }
const Polynomial& Trajectory::polynomial() const { return p_; }