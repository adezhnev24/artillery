#pragma once
#include "Circle.hpp"
#include "Rectangle.hpp"
#include "Hill.hpp"

bool intersect_circ_rect(const Circle& circ, const Rectangle& rect);

// Проверяет, касается ли или пересекает ли шар поверхность холма (касание <= считается попаданием).
bool ball_touches_hill(const Circle& ball, const Hill& hill);
