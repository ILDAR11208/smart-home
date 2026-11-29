#nullable enable
using System;

namespace SmartHome;

/// <summary>
/// Термометр.
/// В ЛР 6 поверх Equals и GetHashCode перегружены операторы == и != (сравнение по SerialNumber).
/// </summary>
public class TemperatureSensor : BaseDevice, IControllable, IComparable<TemperatureSensor>
{
    private double _temperature;
    public string SerialNumber { get; }
    public bool IsActive { get; private set; } = true;

    public double Temperature
    {
        get => _temperature;
        set
        {
            if (value < -50.0 || value > 100.0)
            {
                throw new InvalidParameterException("температура", $"значение {value:F1} C выходит за пределы [-50, +100] C!");
            }
            _temperature = value;
        }
    }

    public TemperatureSensor(string name, Room room, double temp, string serial)
        : base(name, room)
    {
        SerialNumber = serial;
        Temperature = temp;
    }

    public override int PollInterval => 30;

    public new string GetDeviceType() => "Прецизионный термометр";

    public override string Describe() =>
        $"{base.Describe()} -> [Температура: {Temperature:F1} °C, S/N: {SerialNumber}]";

    public void TurnOn()
    {
        IsActive = true;
        Console.WriteLine($"  [IControllable] Термометр '{Name}' включён.");
    }

    public void TurnOff()
    {
        IsActive = false;
        Console.WriteLine($"  [IControllable] Термометр '{Name}' выключен.");
    }

    public void ExecuteCommand(string command)
    {
        Console.WriteLine($"  [IControllable] Термометр '{Name}' выполнил команду: {command}");
    }

    public int CompareTo(TemperatureSensor? other)
    {
        if (other is null) return 1;
        return Temperature.CompareTo(other.Temperature);
    }

    // Переопределение Equals и GetHashCode (как в ЛР 4) + перегрузка == и != в ЛР 6
    public override bool Equals(object? obj) =>
        obj is TemperatureSensor other && SerialNumber == other.SerialNumber;

    public override int GetHashCode() => SerialNumber.GetHashCode();

    public static bool operator ==(TemperatureSensor? left, TemperatureSensor? right) =>
        Equals(left, right);

    public static bool operator !=(TemperatureSensor? left, TemperatureSensor? right) =>
        !Equals(left, right);
}
