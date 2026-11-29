#include "base_device.hpp"
#include "temperature_sensor.hpp"
#include "motion_sensor.hpp"
#include "passive_display.hpp"
#include "smart_hub.hpp"
#include "energy_cost.hpp"
#include "smart_math.hpp"
#include "device_utils.hpp"
#include "device_group.hpp"

#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#ifdef _WIN32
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
    std::cout << "       ЛАБОРАТОРНАЯ РАБОТА № 6: СТАТИЧЕСКИЙ ПОЛИМОРФИЗМ (C++20)   " << std::endl;
    std::cout << "==================================================================" << std::endl;

    auto livingRoom = std::make_shared<Room>("Гостиная");
    auto kitchen = std::make_shared<Room>("Кухня");
    auto hallway = std::make_shared<Room>("Прихожая");

    // =========================================================================
    // 1. ПЕРЕГРУЗКА ФУНКЦИЙ И МЕТОДОВ
    // =========================================================================
    std::cout << "\n=== 1. ПЕРЕГРУЗКА ФУНКЦИЙ И МЕТОДОВ ===" << std::endl;

    DeviceRegistry registry;
    registry.push_back(std::make_unique<TemperatureSensor>("Термометр-Зал", livingRoom, 22.8, "SN-T-100"));
    registry.push_back(std::make_unique<MotionSensor>("Радар-Прихожая", hallway, 7));
    registry.push_back(std::make_unique<PassiveDisplay>("Табло-Кухня", kitchen, "Тариф: День"));

    const int targetId = registry[1]->GetId();

    // Компилятор при компиляции выбирает перегрузку по типу второго аргумента
    const BaseDevice* byName = FindDevice(registry, "Термометр-Зал");
    const BaseDevice* byId = FindDevice(registry, targetId);

    std::cout << "Поиск FindDevice(registry, \"Термометр-Зал\") [версия string_view]:\n  -> "
              << (byName ? byName->Describe() : "Не найдено") << std::endl;
    std::cout << "Поиск FindDevice(registry, " << targetId << ") [версия int]:\n  -> "
              << (byId ? byId->Describe() : "Не найдено") << std::endl;

    // Перегрузка метода RaiseAlarm в классе SmartHub
    SmartHub hub("Центральный хаб", std::make_unique<StandardSecurityPolicy>());
    hub.RaiseAlarm("Окно кухни", 2);
    if (byId) {
        hub.RaiseAlarm(*byId, 4);
    }

    // =========================================================================
    // 2. ПЕРЕГРУЗКА ОПЕРАТОРОВ (EnergyCost И TemperatureSensor)
    // =========================================================================
    std::cout << "\n=== 2. ПЕРЕГРУЗКА ОПЕРАТОРОВ ===" << std::endl;

    const EnergyCost dailyTariff{ 18, 50 }; // 18 руб. 50 коп. в сутки
    const EnergyCost baseFee{ 120, 0 };    // 120 руб. 00 коп. базовая плата

    // Арифметические операторы (+, *, симметричное умножение int * EnergyCost) и составные (+=, *=)
    EnergyCost monthlyBill = dailyTariff * 30 + baseFee;
    monthlyBill += EnergyCost{ 0, 75 };

    EnergyCost tripledDaily = 3 * dailyTariff;
    tripledDaily *= 2;

    std::cout << "Тариф в сутки:                  " << dailyTariff << std::endl;
    std::cout << "Базовая плата:                  " << baseFee << std::endl;
    std::cout << "Счёт за 30 дней + доп. 75 коп.: " << monthlyBill << std::endl;
    std::cout << "(3 * тариф) * 2:                " << tripledDaily << std::endl;

    // Операторы сравнения (сгенерированы через operator<=> = default)
    std::cout << "dailyTariff < baseFee:          " << (dailyTariff < baseFee) << std::endl;
    std::cout << "dailyTariff == EnergyCost{18,50}: " << (dailyTariff == EnergyCost{ 18, 50 }) << std::endl;
    std::cout << "monthlyBill > baseFee:          " << (monthlyBill > baseFee) << std::endl;
    std::cout << "dailyTariff != baseFee:         " << (dailyTariff != baseFee) << std::endl;

    // Оператор сравнения == (и автоматический !=) для класса иерархии TemperatureSensor
    TemperatureSensor sensorCopyA("Термометр-1 (запись А)", livingRoom, 21.5, "SN-777");
    TemperatureSensor sensorCopyB("Термометр-1 (запись Б)", kitchen, 24.0, "SN-777");
    TemperatureSensor anotherSensor("Термометр-2", hallway, 21.5, "SN-888");

    std::cout << "\nСравнение TemperatureSensor по серийному номеру:" << std::endl;
    std::cout << "  sensorCopyA == sensorCopyB (одинаковый S/N): " << (sensorCopyA == sensorCopyB) << std::endl;
    std::cout << "  sensorCopyA != anotherSensor (разный S/N):   " << (sensorCopyA != anotherSensor) << std::endl;

    // =========================================================================
    // 3. ДРУЖЕСТВЕННЫЕ ФУНКЦИИ И ОПЕРАТОР ВЫВОДА operator<<
    // =========================================================================
    std::cout << "\n=== 3. ДРУЖЕСТВЕННЫЕ ФУНКЦИИ И ВЫВОД В ПОТОК operator<< ===" << std::endl;
    std::cout << "Вывод EnergyCost через friend operator<< (доступ к закрытому m_kopecks): "
              << monthlyBill << std::endl;

    std::cout << "Вывод иерархии BaseDevice через operator<< (статический оператор + позднее связывание Describe()):\n";
    for (const auto& device : registry) {
        std::cout << "  " << *device << std::endl;
    }

    // =========================================================================
    // 4. ШАБЛОННАЯ ФУНКЦИЯ И КОНЦЕПТ Numeric
    // =========================================================================
    std::cout << "\n=== 4. ШАБЛОННАЯ ФУНКЦИЯ С КОНЦЕПТОМ Numeric ===" << std::endl;
    const int activeSensors = 3;
    const int totalSensors = 4;
    const double usedPowerKw = 2.25;
    const double maxPowerKw = 5.0;

    std::cout << "Доля активных датчиков (CalcLoadPercent<int>):    "
              << CalcLoadPercent(activeSensors, totalSensors) << " %" << std::endl;
    std::cout << "Загрузка электросети (CalcLoadPercent<double>):   "
              << CalcLoadPercent(usedPowerKw, maxPowerKw) << " %" << std::endl;

    // Закомментированные вызовы с недопустимыми типами (отклоняются концептом Numeric при компиляции):
    // CalcLoadPercent(std::string("3"), std::string("12")); // error C7602: связанные ограничения не соблюдаются
    // CalcLoadPercent(dailyTariff, baseFee);                // error C7602: EnergyCost не удовлетворяет концепту Numeric

    // =========================================================================
    // 5. ШАБЛОННЫЙ КЛАСС DeviceGroup<T> С КОНЦЕПТОМ std::derived_from
    // =========================================================================
    std::cout << "\n=== 5. ШАБЛОННЫЙ КЛАСС DeviceGroup<T> ===" << std::endl;

    // Инстанцирование 1: группа только термометров (DeviceGroup<TemperatureSensor>)
    DeviceGroup<TemperatureSensor> tempGroup("Климат-контроль");
    tempGroup.Add(std::make_unique<TemperatureSensor>("Термо-Спальня", livingRoom, 21.0, "SN-T-201"));
    tempGroup.Add(std::make_unique<TemperatureSensor>("Термо-Кухня", kitchen, 24.5, "SN-T-202"));
    tempGroup[1].TurnOff(); // Выключаем второй термометр через operator[]

    std::cout << "Группа '" << tempGroup.GetGroupName() << "': активно "
              << tempGroup.CountActive() << " из " << tempGroup.Size() << std::endl;
    // Прямой доступ к методу TemperatureSensor::GetTemperature() без dynamic_cast!
    std::cout << "  Температура первого датчика напрямую (без приведения типов): "
              << tempGroup[0].GetTemperature() << " C" << std::endl;
    tempGroup.BroadcastCommand("SYNC_CALIBRATION");

    // Инстанцирование 2: общая группа управляемых устройств (DeviceGroup<IControllable>)
    DeviceGroup<IControllable> allControllable("Все управляемые устройства");
    allControllable.Add(std::make_unique<MotionSensor>("Радар-Вход", hallway, 9));

    std::cout << "\nДо MergeFrom: '" << allControllable.GetGroupName() << "' = "
              << allControllable.Size() << ", '" << tempGroup.GetGroupName() << "' = "
              << tempGroup.Size() << std::endl;

    // Вызов шаблонного метода MergeFrom<TemperatureSensor>
    allControllable.MergeFrom(tempGroup);

    std::cout << "После MergeFrom: '" << allControllable.GetGroupName() << "' = "
              << allControllable.Size() << ", '" << tempGroup.GetGroupName() << "' = "
              << tempGroup.Size() << std::endl;
    std::cout << "  Активных в общей группе: " << allControllable.CountActive()
              << " из " << allControllable.Size() << std::endl;
    allControllable.BroadcastCommand("CHECK_STATUS");

    // Закомментированные недопустимые случаи (отклоняются концептом при компиляции):
    // DeviceGroup<PassiveDisplay> invalidGroup("Табло"); // PassiveDisplay не реализует IControllable
    // tempGroup.MergeFrom(allControllable);              // IControllable не является наследником TemperatureSensor

    return 0;
}
