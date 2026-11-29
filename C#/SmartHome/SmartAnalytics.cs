#nullable enable
using System;
using System.Collections.Generic;
using System.Linq;

namespace SmartHome;

public enum TariffZone
{
    Eco,
    Standard,
    Comfort
}

public record DeviceEvent(string RoomName, string DeviceName, int PowerWatts, int AlertLevel, bool Acknowledged);

// Иерархия abstract record — аналог std::variant в C++
public abstract record AutomationAction;
public record PushAlert(string Phone, string Message) : AutomationAction;
public record SirenAlarm(int VolumeDb, int DurationSec) : AutomationAction;
public record PowerCutoff(string ZoneName, EnergyCost SavedPerDay) : AutomationAction;

/// <summary>
/// Монитор нагрузки: доступ к полю текущего экземпляра (_wattLimit) из лямбда-выражения.
/// </summary>
public class AutomationMonitor
{
    public int WattLimit { get; }

    public AutomationMonitor(int wattLimit)
    {
        WattLimit = wattLimit;
    }

    public int CountHighLoadEvents(IEnumerable<DeviceEvent> events) =>
        events.Count(ev => ev.PowerWatts > WattLimit);
}

/// <summary>
/// Калькулятор стоимости энергии: хранит поведение в свойстве Func<int, EnergyCost>
/// (аналог std::function в поле класса C++).
/// </summary>
public class TariffCalculator
{
    public Func<int, EnergyCost> Rule { get; set; }

    public TariffCalculator(Func<int, EnergyCost> rule)
    {
        Rule = rule;
    }

    public EnergyCost CalculateForKwh(int kwh) => Rule(kwh);
}

public static class SmartAnalytics
{
    // Аналог std::array<EnergyCost, 3> — массив фиксированного размера
    public static readonly EnergyCost[] ZoneTariffs =
    {
        new(10, 0),
        new(18, 50),
        new(32, 0)
    };

    public static EnergyCost DailyTariff(TariffZone zone) => ZoneTariffs[(int)zone];

    // Аналог std::span<const EnergyCost> — ReadOnlySpan<EnergyCost>
    public static EnergyCost TotalEnergyCost(ReadOnlySpan<EnergyCost> costs)
    {
        EnergyCost sum = default;
        foreach (var cost in costs)
        {
            sum += cost;
        }
        return sum;
    }

    // Аналог обобщённой лямбды C++ (в C# лямбды не могут быть обобщёнными — используется обобщённый метод)
    public static void PrintAll<T>(string label, IEnumerable<T> items)
    {
        Console.Write($"  {label}: ");
        foreach (var item in items)
        {
            Console.Write($"[{item}] ");
        }
        Console.WriteLine();
    }
}
