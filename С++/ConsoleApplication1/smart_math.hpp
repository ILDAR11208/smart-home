#ifndef SMART_MATH_HPP
#define SMART_MATH_HPP

#include "exceptions.hpp"
#include <concepts>

namespace smarthome {

/// <summary>
/// Концепт C++20: ограничивает шаблон только числовыми типами (целыми или с плавающей точкой).
/// Нечисловые типы (std::string, EnergyCost и т.п.) отклоняются на этапе компиляции.
/// </summary>
template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

/// <summary>
/// Шаблонная функция (вне класса) для расчёта доли нагрузки / активных устройств в процентах.
/// </summary>
template <Numeric T>
[[nodiscard]] double CalcLoadPercent(T active, T total) {
    if (total == static_cast<T>(0)) {
        throw InvalidParameterException("общее количество (total)", "не может быть равно нулю!");
    }
    return 100.0 * static_cast<double>(active) / static_cast<double>(total);
}

} // namespace smarthome

#endif // SMART_MATH_HPP
