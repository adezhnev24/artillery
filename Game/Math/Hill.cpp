#include "Hill.hpp"
#include "Validation.hpp"

Hill::Hill(const Polynomial& p, double a, double b) : p_(p), a_(a), b_(b) {
    require_ordered(a, b, "Hill left boundary a", "Hill right boundary b");
}

double Hill::y(double x) const {
    if (x >= a_ && x <= b_) return p_(x);
    return 0.0;
}

double Hill::a() const { return a_; }
double Hill::b() const { return b_; }
const Polynomial& Hill::polynomial() const { return p_; }
