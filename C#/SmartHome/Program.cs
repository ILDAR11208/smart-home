#nullable enable
using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.InteropServices;
using SmartHome;

Console.OutputEncoding = System.Text.Encoding.UTF8;

Console.WriteLine("==================================================================");
Console.WriteLine(" ЛАБОРАТОРНАЯ РАБОТА № 7: КОЛЛЕКЦИИ, LINQ И ЛЯМБДЫ (C# .NET 8)   ");
Console.WriteLine("==================================================================\n");

var livingRoom = new Room("Гостиная");
var kitchen = new Room("Кухня");
var hallway = new Room("Прихожая");

// =========================================================================
// 1. КОЛЛЕКЦИИ .NET: T[], List<T>, LinkedList<T>, SortedDictionary, Span
// =========================================================================
Console.WriteLine("=== 1. КОЛЛЕКЦИИ .NET ===");

// List<BaseDevice> хранит ссылки на объекты базового и производных типов напрямую
var devices = new List<BaseDevice>
{
    new TemperatureSensor("Термометр-Зал", livingRoom, 22.5, "SN-T-101"),
    new MotionSensor("Радар-Прихожая", hallway, 8),
    new PassiveDisplay("Табло-Кухня", kitchen, "Режим: Стандарт"),
    new TemperatureSensor("Термометр-Кухня", kitchen, 24.1, "SN-T-102")
};

Console.WriteLine("Устройства в List<BaseDevice>:");
devices.ForEach(dev => Console.WriteLine($"  {dev}"));

// Массив T[] (аналог std::array)
Console.WriteLine($"\nТарифы (EnergyCost[]): Eco = {SmartAnalytics.DailyTariff(TariffZone.Eco)}, " +
                  $"Standard = {SmartAnalytics.DailyTariff(TariffZone.Standard)}, " +
                  $"Comfort = {SmartAnalytics.DailyTariff(TariffZone.Comfort)}");

// LinkedList<string> (аналог std::list) — вставка и удаление в середине без сдвига
var commandQueue = new LinkedList<string>(new[] { "SYNC_TIME", "CALIBRATE_ALL", "PING_TEST", "NIGHT_LOCK" });
var queueNode = commandQueue.Find("PING_TEST");
if (queueNode is not null)
{
    commandQueue.AddBefore(queueNode, "CHECK_BATTERY");
    commandQueue.Remove(queueNode);
}
var sortedQueue = commandQueue.OrderBy(cmd => cmd, StringComparer.Ordinal).ToList();

// SortedDictionary<string, EnergyCost> (аналог std::map) — обход по порядку ключей
var roomBills = new SortedDictionary<string, EnergyCost>
{
    ["Гостиная"] = new EnergyCost(140, 20),
    ["Кухня"] = new EnergyCost(215, 0)
};
roomBills["Прихожая"] = roomBills.GetValueOrDefault("Прихожая") + new EnergyCost(35, 50);

Console.WriteLine("\nРасходы по комнатам (SortedDictionary, по алфавиту):");
foreach (var (room, cost) in roomBills)
{
    Console.WriteLine($"  {room}: {cost}");
}
Console.WriteLine($"Есть ли запись для 'Кухня' (ContainsKey): {roomBills.ContainsKey("Кухня")}");

// =========================================================================
// 2. МЕТОДЫ КОЛЛЕКЦИЙ, LINQ И ReadOnlySpan<T>
// =========================================================================
Console.WriteLine("\n=== 2. LINQ, МЕТОДЫ КОЛЛЕКЦИЙ И ReadOnlySpan<T> ===");

// List.Sort и Find (аналоги std::sort и std::find_if)
devices.Sort((a, b) => string.Compare(a.Name, b.Name, StringComparison.CurrentCulture));
BaseDevice? radar = devices.Find(d => d.Name.StartsWith("Радар", StringComparison.Ordinal));
if (radar is not null)
{
    Console.WriteLine($"Find (имя на 'Радар'): {radar}");
}

var events = new List<DeviceEvent>
{
    new("Гостиная", "Кондиционер", 1200, 1, true),
    new("Кухня", "Электроплита", 2100, 4, false),
    new("Прихожая", "Радар-Вход", 15, 5, false),
    new("Гостиная", "Термометр-Зал", 5, 0, true),
    new("Кухня", "Вытяжка", 420, 2, false)
};

// MinBy / MaxBy (аналоги min_element / max_element)
var minPower = events.MinBy(ev => ev.PowerWatts);
var maxPower = events.MaxBy(ev => ev.PowerWatts);
Console.WriteLine($"MinBy (мин. мощность): {minPower?.DeviceName} ({minPower?.PowerWatts} Вт)");
Console.WriteLine($"MaxBy (макс. мощность): {maxPower?.DeviceName} ({maxPower?.PowerWatts} Вт)");

// Any (аналог any_of)
bool hasCritical = events.Any(ev => ev.AlertLevel >= 4);
Console.WriteLine($"Any (тревога >= 4): {hasCritical}");

// ToList() и Where(...).ToList() (аналоги copy и copy_if)
var archive = events.ToList();
var unacknowledged = events.Where(ev => ev.AlertLevel > 0 && !ev.Acknowledged).ToList();
Console.WriteLine($"ToList (архив): {archive.Count}, Where.ToList (неподтверждённые тревоги): {unacknowledged.Count}");

// Ленивая цепочка Where + Select (аналог std::views::filter | std::views::transform)
var alertLabels = events
    .Where(ev => ev.AlertLevel >= 2 && !ev.Acknowledged)
    .Select(ev => $"{ev.RoomName} -> {ev.DeviceName}");

Console.Write("Where | Select (активные тревоги >= 2): ");
foreach (var label in alertLabels)
{
    Console.Write($"[{label}] ");
}
Console.WriteLine();

// Select(...).ToList() (аналог std::transform) + ReadOnlySpan<EnergyCost> (аналог std::span)
var eventCosts = events
    .Select(ev => new EnergyCost((ev.PowerWatts * 6) / 100, (ev.PowerWatts * 6) % 100))
    .ToList();

ReadOnlySpan<EnergyCost> costsSpan = CollectionsMarshal.AsSpan(eventCosts);
Console.WriteLine($"ReadOnlySpan по всему List: {SmartAnalytics.TotalEnergyCost(costsSpan)}, " +
                  $"по первым 2 элементам: {SmartAnalytics.TotalEnergyCost(costsSpan.Slice(0, 2))}, " +
                  $"по массиву тарифов: {SmartAnalytics.TotalEnergyCost(SmartAnalytics.ZoneTariffs)}");

// Remove и RemoveAll (аналоги remove + erase и remove_if + erase)
var batch = new List<string> { "PING_TEST", "DIAGNOSTIC", "PING_TEST", "REBOOT" };
Console.WriteLine($"Contains(\"DIAGNOSTIC\"): {batch.Contains("DIAGNOSTIC")}, IndexOf(\"REBOOT\"): {batch.IndexOf("REBOOT")}");
batch.RemoveAll(cmd => cmd == "PING_TEST");
events.RemoveAll(ev => ev.Acknowledged);
Console.WriteLine($"После RemoveAll (осталось неподтверждённых событий): {events.Count}");

// =========================================================================
// 3. АНАЛОГ std::variant: abstract record + switch
// =========================================================================
Console.WriteLine("\n=== 3. АНАЛОГ std::variant (abstract record + switch) ===");
var actions = new List<AutomationAction>
{
    new PushAlert("+7-999-123-45-67", "Обнаружено движение в прихожей"),
    new SirenAlarm(105, 30),
    new PowerCutoff("Кухня-Силовая", new EnergyCost(45, 50))
};

foreach (var act in actions)
{
    string line = act switch
    {
        PushAlert push => $"  [Push] -> {push.Phone}: {push.Message}",
        SirenAlarm siren => $"  [Сирена] -> {siren.VolumeDb} дБ на {siren.DurationSec} сек.",
        PowerCutoff cutoff => $"  [Отключение линии] -> '{cutoff.ZoneName}', экономия {cutoff.SavedPerDay}/сутки",
        _ => throw new ArgumentOutOfRangeException(nameof(act))
    };
    Console.WriteLine(line);
}

// =========================================================================
// 4. ЗАХВАТ ПЕРЕМЕННЫХ В ЛЯМБДЕ C# (захват самой переменной и поля класса)
// =========================================================================
Console.WriteLine("\n=== 4. ЗАХВАТ ПЕРЕМЕННОЙ В ЛЯМБДЕ C# ===");
int wattLimit = 100;
// В C# лямбда захватывает саму переменную (аналог [&] без риска висячей ссылки)
Func<DeviceEvent, bool> isHighLoad = ev => ev.PowerWatts > wattLimit;
wattLimit = 1000;
Console.WriteLine($"Лямбда после изменения wattLimit 100 -> 1000 (видит новое значение): {archive.Count(isHighLoad)} событий");

var monitor = new AutomationMonitor(300);
Console.WriteLine($"Доступ к полю класса (AutomationMonitor, порог {monitor.WattLimit} Вт): {monitor.CountHighLoadEvents(archive)} событий");

// =========================================================================
// 5. АНАЛОГ std::function В ПОЛЕ: Func<int, EnergyCost>
// =========================================================================
Console.WriteLine("\n=== 5. СВОЙСТВО Func<int, EnergyCost> В КЛАССЕ ===");
var calc = new TariffCalculator(kwh => new EnergyCost(6, 0) * kwh);
Console.WriteLine($"Дневной тариф (15 кВт*ч):  {calc.CalculateForKwh(15)}");

calc.Rule = kwh =>
{
    var discounted = new EnergyCost(3, 0) * kwh;
    var cap = new EnergyCost(50, 0);
    return discounted < cap ? discounted : cap;
};
Console.WriteLine($"Льготный тариф (15 кВт*ч): {calc.CalculateForKwh(15)}");
Console.WriteLine($"Льготный тариф (30 кВт*ч): {calc.CalculateForKwh(30)}");

// =========================================================================
// 6. АНАЛОГ ОБОБЩЁННОЙ ЛЯМБДЫ: ОБОБЩЁННЫЙ МЕТОД PrintAll<T>
// =========================================================================
Console.WriteLine("\n=== 6. ОБОБЩЁННЫЙ МЕТОД PrintAll<T> (ВМЕСТО ОБОБЩЁННОЙ ЛЯМБДЫ) ===");
SmartAnalytics.PrintAll("LinkedList->OrderBy (очередь)", sortedQueue);
SmartAnalytics.PrintAll("List<EnergyCost> (тарифы)", eventCosts);
SmartAnalytics.PrintAll("List<string> (после RemoveAll)", batch);

EnergyCost totalSaved = default;
foreach (var cutoff in actions.OfType<PowerCutoff>())
{
    totalSaved += cutoff.SavedPerDay;
}
Console.WriteLine($"Суммарная экономия (OfType<PowerCutoff>): {totalSaved}");
