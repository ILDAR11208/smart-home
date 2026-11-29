# Лабораторная работа № 6 — Статический полиморфизм (C++20)

**Предметная область:** Умный дом (вариант 100)  
**Выполнил:** Тухватуллин И. Ф., группа ПИ-51

## Состав файлов
- `energy_cost.hpp` — значимый класс `EnergyCost` (операторы `+`, `+=`, `*`, `*=`, `<=>`, `friend operator<<`).
- `smart_math.hpp` — концепт `Numeric` и шаблонная функция `CalcLoadPercent`.
- `device_utils.hpp` — перегруженные функции поиска `FindDevice` (по имени и по ID).
- `device_group.hpp` — шаблонный класс `DeviceGroup<T>` с концептом `std::derived_from<T, IControllable>` и шаблонным методом `MergeFrom<U>`.
- `base_device.hpp/.cpp`, `temperature_sensor.hpp/.cpp`, `motion_sensor.hpp/.cpp`, `passive_display.hpp`, `smart_hub.hpp`, `icontrollable.hpp`, `isecurity_policy.hpp`, `room.hpp`, `exceptions.hpp`.
- `main.cpp` — демонстрационная программа.

## Сборка и запуск из командной строки (C++20)

### MSVC (Developer Command Prompt for VS 2022)
```bat
cd С++/ConsoleApplication1
cl /std:c++20 /EHsc /utf-8 /W4 base_device.cpp temperature_sensor.cpp motion_sensor.cpp main.cpp /Fe:app.exe
app.exe
```

### g++ (MinGW / GCC)
```bash
cd С++/ConsoleApplication1
g++ -std=c++20 -Wall -Wextra base_device.cpp temperature_sensor.cpp motion_sensor.cpp main.cpp -o app
./app
```
