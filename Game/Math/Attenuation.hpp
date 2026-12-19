#pragma once

// вычисляет коэффициент яркости [0,1] по закону Бугера:
// 1.0 при s <= s0, иначе exp(-mu * (s - s0))
// допустимые значения: s,s0 >= 0, mu > 0 
double bouguer_attenuation(double s, double s0, double mu);