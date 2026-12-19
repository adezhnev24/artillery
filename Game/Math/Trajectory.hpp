#pragma once
#include "../../AD_lib/polynom.hpp"

class Trajectory {
private:
    Polynomial p_;
    double x0_, y0_;
    double vx_;

public:
    Trajectory(double x0, double y0, double angle_deg, double v0, double g);

    double y(double x) const;
    double x0() const;
    double y0() const;
    double vx() const;
    const Polynomial& polynomial() const;
};