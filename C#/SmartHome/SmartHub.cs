#nullable enable
using System;
using System.Collections.Generic;

namespace SmartHome;

/// <summary>
/// Главный контроллер умного дома (SmartHub).
/// В ЛР 6 добавлены перегрузки методов FindDevice (по имени и по ID) и RaiseAlarm (по имени и по BaseDevice).
/// </summary>
public class SmartHub
{
    public string Name { get; }
    private ISecurityPolicy _policy;

    public SmartHub(string name, ISecurityPolicy policy)
    {
        Name = name;
        _policy = policy;
        Console.WriteLine($"[SmartHub] Хаб '{Name}' запущен. Активная политика: {_policy.PolicyName}");
    }

    public void SetPolicy(ISecurityPolicy newPolicy)
    {
        Console.WriteLine($"\n[SmartHub] Смена политики: '{_policy.PolicyName}' -> '{newPolicy.PolicyName}'");
        _policy = newPolicy;
    }

    // Перегрузка 1: поиск устройства в списке по имени
    public static BaseDevice? FindDevice(IEnumerable<BaseDevice> devices, string name)
    {
        foreach (var device in devices)
        {
            if (device.Name == name)
            {
                return device;
            }
        }
        return null;
    }

    // Перегрузка 2: поиск устройства в списке по ID
    public static BaseDevice? FindDevice(IEnumerable<BaseDevice> devices, int id)
    {
        foreach (var device in devices)
        {
            if (device.Id == id)
            {
                return device;
            }
        }
        return null;
    }

    // Перегрузка 1: тревога по имени источника
    public void RaiseAlarm(string deviceName, int severity)
    {
        Console.WriteLine("[SmartHub] Тревога (по имени)! Передача объекту политики...");
        _policy.OnAlarm(deviceName, severity);
    }

    // Перегрузка 2: тревога от конкретного объекта BaseDevice
    public void RaiseAlarm(BaseDevice device, int severity)
    {
        Console.WriteLine($"[SmartHub] Тревога от устройства [ID {device.Id}]! Передача объекту политики...");
        _policy.OnAlarm(device.Name, severity);
    }

    public void SendEmergencyCommand(IControllable device, string command)
    {
        Console.WriteLine("  [SmartHub -> IControllable] Отправка команды через интерфейс...");
        device.ExecuteCommand(command);
    }

    public void TryToggleDevice(BaseDevice device)
    {
        Console.WriteLine($"  Проверка поддержки управления для '{device.Name}'...");
        if (device is IControllable controllable)
        {
            if (controllable.IsActive) controllable.TurnOff();
            else controllable.TurnOn();
        }
        else
        {
            Console.WriteLine("  -> Устройство является пассивным (не поддерживает IControllable).");
        }
    }
}
