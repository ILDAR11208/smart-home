#ifndef ENERGY_COST_HPP
#define ENERGY_COST_HPP

#include "exceptions.hpp"
#include <compare>
#include <cstdlib>
#include <iomanip>
#include <iostream>

namespace smarthome {

/// <summary>
/// Значимый класс: стоимость потреблённой электроэнергии / тарифа умного дома.
/// Хранит сумму в копейках для точных расчётов без погрешности float/double.
/// Демонстрирует перегрузку арифметических, составных, сравнительных операторов (C++20 <=>) и friend operator<<.
/// </summary>
class EnergyCost {
private:
    long long m_kopecks{ 0 };

public:
    EnergyCost() = default;

    explicit EnergyCost(long long rubles, int kopecks = 0)
        : m_kopecks{ rubles * 100 + kopecks } {
        if (rubles < 0 || kopecks < 0 || kopecks >= 100) {
            throw InvalidParameterException(
                "стоимость электроэнергии",
                "рубли должны быть >= 0, а копейки в диапазоне [0; 99]!");
        }
    }

    [[nodiscard]] long long GetTotalKopecks() const noexcept {
        return m_kopecks;
    }

    // Составное присваивание — метод: меняет текущий объект
    EnergyCost& operator+=(EnergyCost other) noexcept {
        m_kopecks += other.m_kopecks;
        return *this;
    }

    EnergyCost& operator*=(int multiplier) {
        if (multiplier < 0) {
            throw InvalidParameterException("множитель стоимости", "не может быть отрицательным!");
        }
        m_kopecks *= multiplier;
        return *this;
    }

    // Симметричные бинарные операторы — свободные дружественные функции, выраженные через += и *=
    friend EnergyCost operator+(EnergyCost left, EnergyCost right) noexcept {
        left += right;
        return left;
    }

    friend EnergyCost operator*(EnergyCost cost, int multiplier) {
        cost *= multiplier;
        return cost;
    }

    friend EnergyCost operator*(int multiplier, EnergyCost cost) {
        return cost * multiplier;
    }

    // Все шесть операторов сравнения: ==, !=, <, <=, >, >= (согласованы между собой)
    auto operator<=>(const EnergyCost&) const = default;

    // Дружественная функция вывода в поток: нужен доступ к закрытому полю m_kopecks
    friend std::ostream& operator<<(std::ostream& out, EnergyCost cost) {
        const long long rub = cost.m_kopecks / 100;
        const long long kop = std::abs(cost.m_kopecks % 100);
        return out << rub << "," << std::setw(2) << std::setfill('0') << kop
                   << std::setfill(' ') << " руб.";
    }
};

} // namespace smarthome

#endif // ENERGY_COST_HPP
