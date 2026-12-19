#pragma once

namespace render_constants {
inline constexpr int HILL_STEPS = 100;       // число сегментов аппроксимации холма
inline constexpr float RAIL_HEIGHT_PX = 4.f; // толщина рельсы под движущейся целью (в пикселях)

// пушка (размеры в единицах мира и точки привязки в долях текстуры)
inline constexpr double CANNON_BASE_WORLD_W = 3.0;   // ширина лафета (в единицах мира)
inline constexpr double CANNON_BARREL_WORLD_W = 2.5; // длина ствола (в единицах мира)
inline constexpr float BARREL_ORIGIN_X = 0.48f;      // x-координата точки вращения ствола (в долях ширины)
inline constexpr float BARREL_ORIGIN_Y = 0.5f;       // y-координата точки вращения ствола (в долях высоты)
inline constexpr float BASE_ORIGIN_X = 0.7f;         // x-координата опорной точки лафета (в долях ширины)

// предпросмотр траектории
inline constexpr float DOT_RADIUS_PX = 3.5f; // радиус точки траектории (в пикселях)

// резинка прицела
inline constexpr float HANDLE_RAD_PX = 6.f; // радиус кружка на конце резинки (в пикселях)

// очередь снарядов в углу экрана (HUD)
inline constexpr float AMMO_ICON_RAD_PX = 15.f;    // радиус иконки активного снаряда (в пикселях)
inline constexpr float AMMO_INACTIVE_SCALE = 0.7f; // масштаб иконок неактивных снарядов в очереди
inline constexpr float AMMO_ICON_POS_PX = 40.f;    // отступ первой иконки от левого верхнего угла (в пикселях)
inline constexpr float AMMO_ICON_STEP_PX = 38.f;   // шаг между иконками снарядов в очереди (в пикселях)

// взрыв
inline constexpr float EXPLOSION_MIN_SCALE = 0.35f; // начальный масштаб спрайта взрыва в момент детонации
} // namespace render_constants