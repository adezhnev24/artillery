#pragma once

namespace constants {
inline constexpr double PI = 3.14159265358979323846; // число пи

inline constexpr double MIN_ANGLE = 0.0;  // минимальный угол выстрела пушки (в градусах)
inline constexpr double MAX_ANGLE = 89.0; // максимальный угол выстрела пушки (в градусах)
inline constexpr double MIN_V0 = 1.0;     // минимальная начальная скорость выстрела (в единицах мира в секунду)
inline constexpr double MAX_V0 = 40.0;    // максимальная начальная скорость выстрела (в единицах мира в секунду)

// границы игрового мира (соотношение сторон 16:9)
inline constexpr double WORLD_MIN_X = -4.0; // левая граница мира (в единицах мира)
inline constexpr double WORLD_MAX_X = 44.0; // правая граница мира (в единицах мира)
inline constexpr double WORLD_MIN_Y = -3.0; // нижняя граница мира (в единицах мира)
inline constexpr double WORLD_MAX_Y = 24.0; // верхняя граница мира (в единицах мира)

inline constexpr double WORLD_W = WORLD_MAX_X - WORLD_MIN_X; // ширина мира (48)
inline constexpr double WORLD_H = WORLD_MAX_Y - WORLD_MIN_Y; // высота мира (27)

inline constexpr double DEFAULT_GRAVITY = 9.8;  // ускорение свободного падения по умолчанию (g)
inline constexpr double DEFAULT_CANNON_X = 1.0; // позиция пушки по x по умолчанию (в единицах мира)
inline constexpr double DEFAULT_CANNON_Y = 1.1; // высота оси вращения ствола по y по умолчанию (в единицах мира)
} // namespace constants