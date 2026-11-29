#nullable enable
using System;
using System.Collections.Generic;
using SmartHome;

Console.OutputEncoding = System.Text.Encoding.UTF8;

Console.WriteLine("==================================================================");
Console.WriteLine("       ЛАБОРАТОРНАЯ РАБОТА № 6: СТАТИЧЕСКИЙ ПОЛИМОРФИЗМ (C#)      ");
Console.WriteLine("==================================================================\n");

var livingRoom = new Room("Гостиная");
var kitchen = new Room("Кухня");
var hallway = new Room("Прихожая");

// =========================================================================
// 1. ПЕРЕГРУЗКА МЕТОДОВ
// =========================================================================
Console.WriteLine("=== 1. ПЕРЕГРУЗКА МЕТОДОВ ===");
var registry = new List<BaseDevice>
{
    new TemperatureSensor("Термометр-Зал", livingRoom, 22.8, "SN-T-100"),
    new MotionSensor("Радар-Прихожая", hallway, 7),
    new PassiveDisplay("Табло-Кухня", kitchen, "Тариф: День")
};

int targetId = registry[1].Id;
BaseDevice? byName = SmartHub.FindDevice(registry, "Термометр-Зал");
BaseDevice? byId = SmartHub.FindDevice(registry, targetId);

Console.WriteLine($"Поиск FindDevice(registry, \"Термометр-Зал\") [string]:\n  -> {byName}");
Console.WriteLine($"Поиск FindDevice(registry, {targetId}) [int]:\n  -> {byId}");

var hub = new SmartHub("Центральный хаб", new StandardSecurityPolicy());
hub.RaiseAlarm("Окно кухни", 2);
if (byId is not null)
{
    hub.RaiseAlarm(byId, 4);
}

// =========================================================================
// 2. ПЕРЕГРУЗКА ОПЕРАТОРОВ (EnergyCost И TemperatureSensor)
// =========================================================================
Console.WriteLine("\n=== 2. ПЕРЕГРУЗКА ОПЕРАТОРОВ ===");
var dailyTariff = new EnergyCost(18, 50);
var baseFee = new EnergyCost(120, 0);

EnergyCost monthlyBill = dailyTariff * 30 + baseFee;
monthlyBill += new EnergyCost(0, 75);

EnergyCost tripledDaily = 3 * dailyTariff;
tripledDaily *= 2;

Console.WriteLine($"Тариф в сутки:                  {dailyTariff}");
Console.WriteLine($"Базовая плата:                  {baseFee}");
Console.WriteLine($"Счёт за 30 дней + доп. 75 коп.: {monthlyBill}");
Console.WriteLine($"(3 * тариф) * 2:                {tripledDaily}");
Console.WriteLine($"dailyTariff < baseFee:          {dailyTariff < baseFee}");
Console.WriteLine($"dailyTariff == (18,50):         {dailyTariff == new EnergyCost(18, 50)}");
Console.WriteLine($"monthlyBill > baseFee:          {monthlyBill > baseFee}");
Console.WriteLine($"dailyTariff != baseFee:         {dailyTariff != baseFee}");

var sensorCopyA = new TemperatureSensor("Термометр-1 (запись А)", livingRoom, 21.5, "SN-777");
var sensorCopyB = new TemperatureSensor("Термометр-1 (запись Б)", kitchen, 24.0, "SN-777");
var anotherSensor = new TemperatureSensor("Термометр-2", hallway, 21.5, "SN-888");

Console.WriteLine("\nСравнение TemperatureSensor через перегруженные == / != (поверх Equals/GetHashCode):");
Console.WriteLine($"  sensorCopyA == sensorCopyB (одинаковый S/N): {sensorCopyA == sensorCopyB}");
Console.WriteLine($"  sensorCopyA != anotherSensor (разный S/N):   {sensorCopyA != anotherSensor}");

// =========================================================================
// 3. АНАЛОГ friend В C#: МОДИФИКАТОР internal И ПЕРЕОПРЕДЕЛЕНИЕ ToString()
// =========================================================================
Console.WriteLine("\n=== 3. АНАЛОГ friend (internal) И ВЫВОД ЧЕРЕЗ ToString() ===");
AuditReporter.PrintInternalAudit(monthlyBill, "Счёт за месяц");

Console.WriteLine("Полиморфный вывод устройств через переопределённый ToString():");
foreach (var device in registry)
{
    Console.WriteLine($"  {device}");
}

// =========================================================================
// 4. ОБОБЩЁННЫЙ МЕТОД С ОГРАНИЧЕНИЕМ where T : INumber<T>
// =========================================================================
Console.WriteLine("\n=== 4. ОБОБЩЁННЫЙ МЕТОД С ОГРАНИЧЕНИЕМ INumber<T> ===");
Console.WriteLine($"Доля активных датчиков (CalcLoadPercent<int>):    {SmartMath.CalcLoadPercent(3, 4)} %");
Console.WriteLine($"Загрузка электросети (CalcLoadPercent<double>):   {SmartMath.CalcLoadPercent(2.25, 5.0)} %");

// Закомментированные недопустимые вызовы (ошибка компиляции CS0311):
// SmartMath.CalcLoadPercent("3", "12");       // string не реализует INumber<string>
// SmartMath.CalcLoadPercent(dailyTariff, baseFee); // EnergyCost не реализует INumber<EnergyCost>

// =========================================================================
// 5. ОБОБЩЁННЫЙ КЛАСС DeviceGroup<T> С ОГРАНИЧЕНИЕМ where T : IControllable
// =========================================================================
Console.WriteLine("\n=== 5. ОБОБЩЁННЫЙ КЛАСС DeviceGroup<T> ===");

// Инстанцирование 1: группа только термометров
var tempGroup = new DeviceGroup<TemperatureSensor>("Климат-контроль");
tempGroup.Add(new TemperatureSensor("Термо-Спальня", livingRoom, 21.0, "SN-T-201"));
tempGroup.Add(new TemperatureSensor("Термо-Кухня", kitchen, 24.5, "SN-T-202"));
tempGroup[1].TurnOff(); // Использование индексатора this[int]

Console.WriteLine($"Группа '{tempGroup.GroupName}': активно {tempGroup.CountActive()} из {tempGroup.Count}");
Console.WriteLine($"  Температура первого датчика напрямую (без приведения типов): {tempGroup[0].Temperature:F1} C");
tempGroup.BroadcastCommand("SYNC_CALIBRATION");

// Инстанцирование 2: общая группа всех управляемых устройств
var allControllable = new DeviceGroup<IControllable>("Все управляемые устройства");
allControllable.Add(new MotionSensor("Радар-Вход", hallway, 9));

Console.WriteLine($"\nДо MergeFrom: '{allControllable.GroupName}' = {allControllable.Count}, '{tempGroup.GroupName}' = {tempGroup.Count}");
allControllable.MergeFrom(tempGroup);
Console.WriteLine($"После MergeFrom: '{allControllable.GroupName}' = {allControllable.Count}, '{tempGroup.GroupName}' = {tempGroup.Count}");
Console.WriteLine($"  Активных в общей группе: {allControllable.CountActive()} из {allControllable.Count}");
allControllable.BroadcastCommand("CHECK_STATUS");

// Закомментированные недопустимые случаи (ошибка компиляции CS0311):
// var badGroup = new DeviceGroup<PassiveDisplay>("Табло"); // PassiveDisplay не реализует IControllable
// tempGroup.MergeFrom(allControllable);                    // IControllable не наследует TemperatureSensor
