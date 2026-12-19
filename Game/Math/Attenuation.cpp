#include "Attenuation.hpp"

#include <cmath>
#include "Validation.hpp"

double bouguer_attenuation(double s, double s0, double mu) {
    require_non_negative(s, "Arc length s");
    require_non_negative(s0, "Fade start distance s0");
    require_positive(mu, "Attenuation coefficient mu");

    if (s <= s0) return 1.0;
    return std::exp(-mu * (s - s0));
}
