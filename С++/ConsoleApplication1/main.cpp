#include "base_device.hpp"
#include "temperature_sensor.hpp"
#include "motion_sensor.hpp"
#include "passive_display.hpp"
#include "energy_cost.hpp"
#include "smart_analytics.hpp"

#include <algorithm>
#include <array>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <memory>
#include <ranges>
#include <span>
#include <string>
#include <variant>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

using namespace smarthome;

int main() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    std::cout << std::boolalpha;
    std::cout << "==================================================================" << std::endl;
    std::cout << " ЛАБОРАТОРНАЯ РАБОТА № 7: КОНТЕЙНЕРЫ, АЛГОРИТМЫ И ЛЯМБДЫ (C++20)  " << std::endl;
    std::cout << "==================================================================" << std::endl;

    auto livingRoom = std::make_shared<Room>("Гостиная");
    auto kitchen = std::make_shared<Room>("Кухня");
    auto hallway = std::make_shared<Room>("Прихожая");

    // =========================================================================
    // 1. КОНТЕЙНЕРЫ STL: vector (иерархия), array, list, map, span
    // =========================================================================
    std::cout << "\n=== 1. КОНТЕЙНЕРЫ STL ===" << std::endl;

    // 1.1. std::vector<std::unique_ptr<BaseDevice>> — хранение базового и производных типов
    std::vector<std::unique_ptr<BaseDevice>> devices;
    devices.push_back(std::make_unique<TemperatureSensor>("Термометр-Зал", livingRoom, 22.5, "SN-T-101"));
    devices.push_back(std::make_unique<MotionSensor>("Радар-Прихожая", hallway, 8));
    devices.push_back(std::make_unique<PassiveDisplay>("Табло-Кухня", kitchen, "Режим: Стандарт"));
    devices.push_back(std::make_unique<TemperatureSensor>("Термометр-Кухня", kitchen, 24.1, "SN-T-102"));

    std::cout << "Устройства в std::vector<std::unique_ptr<BaseDevice>>:\n";
    std::ranges::for_each(devices, [](const auto& dev) {
        std::cout << "  " << *dev << "\n";
    });

    // 1.2. std::array — фиксированный набор тарифов по зонам
    std::cout << "\nТарифы (std::array<EnergyCost, 3>): Eco = " << DailyTariff(TariffZone::Eco)
              << ", Standard = " << DailyTariff(TariffZone::Standard)
              << ", Comfort = " << DailyTariff(TariffZone::Comfort) << "\n";

    // 1.3. std::list — очередь команд, где часты вставки/удаления в середине и поиск
    std::list<std::string> commandQueue{ "SYNC_TIME", "CALIBRATE_ALL", "PING_TEST", "NIGHT_LOCK" };
    auto queuePos = std::ranges::find(commandQueue, std::string{ "PING_TEST" });
    if (queuePos != commandQueue.end()) {
        commandQueue.insert(queuePos, "CHECK_BATTERY"); // вставка в середину без сдвига остальных узлов
        commandQueue.erase(queuePos);                   // удаление найденного элемента
    }
    commandQueue.sort(); // собственный метод сортировки списка

    // 1.4. std::map — упорядоченный справочник расходов по комнатам
    std::map<std::string, EnergyCost> roomBills{
        { "Гостиная", EnergyCost{ 140, 20 } },
        { "Кухня", EnergyCost{ 215, 0 } }
    };
    roomBills["Прихожая"] += EnergyCost{ 35, 50 }; // создаётся 0 и добавляется 35,50

    std::cout << "\nРасходы по комнатам (std::map, по алфавиту):\n";
    for (const auto& [room, cost] : roomBills) {
        std::cout << "  " << room << ": " << cost << "\n";
    }
    std::cout << "Есть ли запись для 'Кухня' (contains): " << roomBills.contains("Кухня") << "\n";

    // =========================================================================
    // 2. АЛГОРИТМЫ И ПРЕДСТАВЛЕНИЯ (std::ranges, std::views) + std::span
    // =========================================================================
    std::cout << "\n=== 2. АЛГОРИТМЫ, ПРЕДСТАВЛЕНИЯ И std::span ===" << std::endl;

    // 2.1. Сортировка и поиск по иерархии устройств
    std::ranges::sort(devices, [](const auto& left, const auto& right) {
        return left->GetName() < right->GetName();
    });
    auto foundDev = std::ranges::find_if(devices, [](const auto& dev) {
        return dev->GetName().starts_with("Радар");
    });
    if (foundDev != devices.end()) {
        std::cout << "find_if (имя на 'Радар'): " << **foundDev << "\n";
    }

    // 2.2. События энергопотребления и тревог
    std::vector<DeviceEvent> events{
        { "Гостиная", "Кондиционер", 1200, 1, true },
        { "Кухня", "Электроплита", 2100, 4, false },
        { "Прихожая", "Радар-Вход", 15, 5, false },
        { "Гостиная", "Термометр-Зал", 5, 0, true },
        { "Кухня", "Вытяжка", 420, 2, false }
    };

    // min_element и max_element
    auto minPower = std::ranges::min_element(events, [](const DeviceEvent& a, const DeviceEvent& b) {
        return a.powerWatts < b.powerWatts;
    });
    auto maxPower = std::ranges::max_element(events, [](const DeviceEvent& a, const DeviceEvent& b) {
        return a.powerWatts < b.powerWatts;
    });
    std::cout << "min_element (мин. мощность): " << minPower->deviceName << " (" << minPower->powerWatts << " Вт)\n";
    std::cout << "max_element (макс. мощность): " << maxPower->deviceName << " (" << maxPower->powerWatts << " Вт)\n";

    // any_of
    const bool hasCritical = std::ranges::any_of(events, [](const DeviceEvent& ev) {
        return ev.alertLevel >= 4;
    });
    std::cout << "any_of (тревога >= 4): " << hasCritical << "\n";

    // copy и copy_if
    std::vector<DeviceEvent> archive;
    std::ranges::copy(events, std::back_inserter(archive));

    std::vector<DeviceEvent> unacknowledged;
    std::ranges::copy_if(events, std::back_inserter(unacknowledged), [](const DeviceEvent& ev) {
        return ev.alertLevel > 0 && !ev.acknowledged;
    });
    std::cout << "copy (архив): " << archive.size() << ", copy_if (неподтверждённые тревоги): " << unacknowledged.size() << "\n";

    // std::views::filter | std::views::transform (ленивый просмотр без копирования)
    auto isCritical = [](const DeviceEvent& ev) { return ev.alertLevel >= 2 && !ev.acknowledged; };
    auto formatAlert = [](const DeviceEvent& ev) { return ev.roomName + " -> " + ev.deviceName; };

    std::cout << "views::filter | views::transform (активные тревоги >= 2): ";
    for (const auto& label : events | std::views::filter(isCritical) | std::views::transform(formatAlert)) {
        std::cout << "[" << label << "] ";
    }
    std::cout << "\n";

    // std::transform + std::span
    std::vector<EnergyCost> eventCosts;
    std::ranges::transform(events, std::back_inserter(eventCosts), [](const DeviceEvent& ev) {
        // Условный расчёт стоимости за 10 часов работы (1 кВт = 6 руб.)
        return EnergyCost{ (ev.powerWatts * 6) / 100, (ev.powerWatts * 6) % 100 };
    });
    std::cout << "std::span по всему vector: " << TotalEnergyCost(eventCosts)
              << ", по первым 2 элементам: " << TotalEnergyCost(std::span{ eventCosts }.first(2))
              << ", по std::array тарифов: " << TotalEnergyCost(ZONE_TARIFFS) << "\n";

    // std::remove + erase и std::remove_if + erase
    std::vector<std::string> batch{ "PING_TEST", "DIAGNOSTIC", "PING_TEST", "REBOOT" };
    auto remBatch = std::ranges::remove(batch, std::string{ "PING_TEST" });
    batch.erase(remBatch.begin(), remBatch.end());

    auto remEvents = std::ranges::remove_if(events, [](const DeviceEvent& ev) { return ev.acknowledged; });
    events.erase(remEvents.begin(), remEvents.end());
    std::cout << "После remove_if + erase (осталось неподтверждённых событий): " << events.size() << "\n";

    // =========================================================================
    // 3. std::variant И std::visit
    // =========================================================================
    std::cout << "\n=== 3. std::variant И std::visit ===" << std::endl;
    std::vector<AutomationAction> actions{
        PushAlert{ "+7-999-123-45-67", "Обнаружено движение в прихожей" },
        SirenAlarm{ 105, 30 },
        PowerCutoff{ "Кухня-Силовая", EnergyCost{ 45, 50 } }
    };

    for (const AutomationAction& act : actions) {
        std::visit(Overloaded{
            [](const PushAlert& push) {
                std::cout << "  [Push] -> " << push.phone << ": " << push.message << "\n";
            },
            [](const SirenAlarm& siren) {
                std::cout << "  [Сирена] -> " << siren.volumeDb << " дБ на " << siren.durationSec << " сек.\n";
            },
            [](const PowerCutoff& cutoff) {
                std::cout << "  [Отключение линии] -> '" << cutoff.zoneName
                          << "', экономия " << cutoff.savedPerDay << "/сутки\n";
            }
        }, act);
    }
    if (const auto* sirenPtr = std::get_if<SirenAlarm>(&actions[1])) {
        std::cout << "Проверка std::get_if<SirenAlarm>: громкость = " << sirenPtr->volumeDb << " дБ\n";
    }

    // =========================================================================
    // 4. ЗАХВАТ ПЕРЕМЕННЫХ В ЛЯМБДЕ (по значению, по ссылке, [this])
    // =========================================================================
    std::cout << "\n=== 4. ЗАХВАТ ПЕРЕМЕННЫХ ([limit], [&limit], [this]) ===" << std::endl;
    int wattLimit = 100;
    auto byValue = [wattLimit](const DeviceEvent& ev) {
        return ev.powerWatts > wattLimit;
    };
    auto byReference = [&wattLimit](const DeviceEvent& ev) {
        return ev.powerWatts > wattLimit;
    };
    wattLimit = 1000; // меняем переменную ПОСЛЕ создания обеих лямбд

    std::cout << "По значению [wattLimit] (зафиксировано 100 Вт):  "
              << std::ranges::count_if(archive, byValue) << " событий\n";
    std::cout << "По ссылке [&wattLimit] (видит новое 1000 Вт): "
              << std::ranges::count_if(archive, byReference) << " событий\n";

    AutomationMonitor monitor(300);
    std::cout << "Захват [this] в AutomationMonitor (порог " << monitor.GetWattLimit() << " Вт): "
              << monitor.CountHighLoadEvents(archive) << " событий\n";

    // =========================================================================
    // 5. std::function В ПОЛЕ КЛАССА (СМЕНА ПОВЕДЕНИЯ ЛЯМБДОЙ)
    // =========================================================================
    std::cout << "\n=== 5. std::function В ПОЛЕ КЛАССА ===" << std::endl;
    TariffCalculator calc{ [](int kwh) { return EnergyCost{ 6, 0 } * kwh; } };
    std::cout << "Дневной тариф (15 кВт*ч):  " << calc.CalculateForKwh(15) << "\n";

    // Заменяем поведение на льготное (3 руб/кВт*ч, но не дороже 50 руб.)
    calc.SetRule([](int kwh) {
        return std::min(EnergyCost{ 3, 0 } * kwh, EnergyCost{ 50, 0 });
    });
    std::cout << "Льготный тариф (15 кВт*ч): " << calc.CalculateForKwh(15) << "\n";
    std::cout << "Льготный тариф (30 кВт*ч): " << calc.CalculateForKwh(30) << "\n";

    // =========================================================================
    // 6. ОБОБЩЁННАЯ ЛЯМБДА (auto / шаблонная C++20)
    // =========================================================================
    std::cout << "\n=== 6. ОБОБЩЁННАЯ ЛЯМБДА ===" << std::endl;
    auto printContainer = [](std::string_view label, const auto& container) {
        std::cout << "  " << label << ": ";
        std::ranges::for_each(container, [](const auto& item) {
            std::cout << "[" << item << "] ";
        });
        std::cout << "\n";
    };

    printContainer("std::list<std::string> (очередь)", commandQueue);
    printContainer("std::vector<EnergyCost> (тарифы)", eventCosts);
    printContainer("std::vector<std::string> (после remove)", batch);

    // Обобщённая лямбда в std::visit с if constexpr (requires)
    EnergyCost totalSaved{};
    std::ranges::for_each(actions, [&totalSaved](const AutomationAction& act) {
        std::visit([&totalSaved](const auto& concrete) {
            if constexpr (requires { concrete.savedPerDay; }) {
                totalSaved += concrete.savedPerDay;
            }
        }, act);
    });
    std::cout << "Суммарная экономия из variant (обобщённая лямбда в std::visit): " << totalSaved << "\n";

    return 0;
}
