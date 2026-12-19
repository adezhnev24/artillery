#pragma once

struct AimVisual {
    bool active = false; // ЛКМ зажата
    bool valid = false; // оттяг длиннее минимального, выстрел возможен
    double anchorX = 0.0; // точка, где нажали ЛКМ
    double anchorY = 0.0;
    double handleX = 0.0; // текущая точка резинки (уже обрезана по maxPull)
    double handleY = 0.0;
    double maxPull = 1.0;
    double minPull = 0.0;
};