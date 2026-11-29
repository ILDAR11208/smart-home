# Лабораторная работа № 7 — Контейнеры, алгоритмы и лямбда-функции (C++20)

**Предметная область:** Умный дом (вариант 100)  
**Выполнил:** Тухватуллин И. Ф., группа ПИ-51

## Состав файлов
- `smart_analytics.hpp` — тарифная таблица `std::array`, структура `DeviceEvent`, функция со `std::span`, `std::variant<PushAlert, SirenAlarm, PowerCutoff>` + `Overloaded`, `AutomationMonitor` (захват `[this]`), `TariffCalculator` (поле `std::function`).
- `main.cpp` — демонстрация контейнеров STL (`array`, `vector`, `list`, `map`, `span`), алгоритмов (`min_element`, `max_element`, `find`, `find_if`, `copy`, `copy_if`, `remove`/`remove_if` + `erase`, `sort`, `transform`, `any_of`), представлений (`std::views::filter`, `std::views::transform`), `std::variant` + `std::visit`, захвата переменных и обобщённых лямбд.
- Иерархия из ЛР 4–6 (`base_device`, `temperature_sensor`, `motion_sensor`, `passive_display`, `energy_cost`, `room`, `exceptions`, `icontrollable`).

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
