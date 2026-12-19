#pragma once

// все функции проверки бросают Invalid_Argument при нарушении условия.
void require_finite(double value, const char* name); // value — конечное число (не NaN и не inf)
void require_positive(double value, const char* name); // value > 0
void require_ordered(double left, double right, const char* left_name, const char* right_name); // left < right
void require_in_range(double value, double lo, double hi, const char* name); // lo <= value <= hi
void require_non_negative(double value, const char* name); // value >= 0