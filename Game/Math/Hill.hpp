#pragma once
#include "../../AD_lib/polynom.hpp"

class Hill {
private:
    Polynomial p_;
    double a_, b_;

public:
    Hill(const Polynomial& p, double a, double b);

    // возвращает высоту холма в точке x.
    // границы [a_, b_] включены: на них возвращается значение полинома, вне отрезка — 0.0 (уровень земли).
    double y(double x) const;

    double a() const;
    double b() const;
    const Polynomial& polynomial() const;
};