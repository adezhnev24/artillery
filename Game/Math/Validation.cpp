#include "Validation.hpp"

#include <cmath>
#include <string>
#include <sstream>
#include "../../AD_lib/exceptions.hpp"

void require_finite(double value, const char* name) {
    if (!std::isfinite(value)) throw Invalid_Argument(std::string(name) + " must be finite!");
}

void require_positive(double value, const char* name) {
    require_finite(value, name);
    if (!(value > 0.0)) throw Invalid_Argument(std::string(name) + " must be positive!");
}

void require_ordered(double left, double right, const char* left_name, const char* right_name) {
    require_finite(left, left_name);
    require_finite(right, right_name);
    if (!(left < right)) throw Invalid_Argument(
        std::string(left_name) + " must be less than " + 
        std::string(right_name) + "!");
}

void require_in_range(double value, double lo, double hi, const char* name) {
    require_ordered(lo, hi, "Range lo", "Range hi");
    require_finite(value, name);
    if (!(value >= lo && value <= hi)) {
        std::ostringstream oss;
        oss << name << " must be in range [" << lo << ", " << hi << "]!";
        throw Invalid_Argument(oss.str());
    }
}

void require_non_negative(double value, const char* name) {
    require_finite(value, name);
    if (!(value >= 0.0)) throw Invalid_Argument(std::string(name) + " must be non-negative!");
}
