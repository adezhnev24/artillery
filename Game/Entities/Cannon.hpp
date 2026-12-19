#pragma once

class Cannon {
private:
    double angle_; // в градусах
    double v0_;

public:
    static constexpr double DEFAULT_ANGLE = 45.0;
    static constexpr double DEFAULT_V0 = 20.0;

    Cannon();
    Cannon(double angle, double v0);

    void set_angle(double angle);
    void set_speed(double v0);
    void aim(double angle, double v0);

    double angle() const;
    double v0() const;
};