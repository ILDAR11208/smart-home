#ifndef SMART_ANALYTICS_HPP
#define SMART_ANALYTICS_HPP

#include "energy_cost.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <functional>
#include <numeric>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <variant>

namespace smarthome {

/// <summary>
/// Тарифные зоны энергопотребления умного дома (фиксированный набор — всегда 3).
/// </summary>
enum class TariffZone {
    Eco,
    Standard,
    Comfort
};

inline const std::array<EnergyCost, 3> ZONE_TARIFFS{
    EnergyCost{ 10, 0 },
    EnergyCost{ 18, 50 },
    EnergyCost{ 32, 0 }
};

[[nodiscard]] inline EnergyCost DailyTariff(TariffZone zone) noexcept {
    return ZONE_TARIFFS[static_cast<std::size_t>(zone)];
}

/// <summary>
/// Запись о событии / энергопотреблении устройства в умном доме.
/// </summary>
struct DeviceEvent {
    std::string roomName{};
    std::string deviceName{};
    int powerWatts{ 0 };
    int alertLevel{ 0 };
    bool acknowledged{ false };
};

/// <summary>
/// Единая функция суммирования через std::span: принимает std::vector, его срез и std::array без копирования.
/// </summary>
[[nodiscard]] inline EnergyCost TotalEnergyCost(std::span<const EnergyCost> costs) {
    return std::accumulate(costs.begin(), costs.end(), EnergyCost{});
}

// Варианты автоматической реакции умного дома для std::variant
struct PushAlert {
    std::string phone{};
    std::string message{};
};

struct SirenAlarm {
    int volumeDb{ 0 };
    int durationSec{ 0 };
};

struct PowerCutoff {
    std::string zoneName{};
    EnergyCost savedPerDay{};
};

using AutomationAction = std::variant<PushAlert, SirenAlarm, PowerCutoff>;

/// <summary>
/// Вспомогательный шаблон для объединения нескольких лямбд в один visitor для std::visit.
/// </summary>
template <typename... Handlers>
struct Overloaded : Handlers... {
    using Handlers::operator()...;
};

/// <summary>
/// Монитор нагрузки: демонстрирует захват [this] в лямбде внутри метода класса.
/// </summary>
class AutomationMonitor {
private:
    int m_wattLimit{ 300 };

public:
    explicit AutomationMonitor(int wattLimit) noexcept
        : m_wattLimit(wattLimit) {
    }

    [[nodiscard]] int GetWattLimit() const noexcept { return m_wattLimit; }

    [[nodiscard]] long long CountHighLoadEvents(std::span<const DeviceEvent> events) const {
        return std::ranges::count_if(events, [this](const DeviceEvent& ev) {
            return ev.powerWatts > m_wattLimit; // доступ к полю через this->m_wattLimit
        });
    }
};

/// <summary>
/// Калькулятор стоимости энергии: хранит поведение в поле std::function и задаёт его лямбдой.
/// </summary>
class TariffCalculator {
private:
    std::function<EnergyCost(int)> m_rateRule{};

public:
    explicit TariffCalculator(std::function<EnergyCost(int)> rule)
        : m_rateRule(std::move(rule)) {
    }

    void SetRule(std::function<EnergyCost(int)> newRule) {
        m_rateRule = std::move(newRule);
    }

    [[nodiscard]] EnergyCost CalculateForKwh(int kwh) const {
        return m_rateRule(kwh);
    }
};

} // namespace smarthome

#endif // SMART_ANALYTICS_HPP
