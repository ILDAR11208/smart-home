#nullable enable
using System;
using System.Collections.Generic;

namespace SmartHome;

/// <summary>
/// Обобщённый класс группы управляемых устройств.
/// Ограничение where T : IControllable проверяется компилятором C# один раз для определения класса.
/// </summary>
public class DeviceGroup<T> where T : IControllable
{
    private readonly List<T> _devices = new();

    public string GroupName { get; }

    public DeviceGroup(string groupName)
    {
        GroupName = groupName;
    }

    // Необобщённые члены класса: используют параметр T
    public void Add(T device) => _devices.Add(device);

    // Индексатор вместо operator[] в C++
    public T this[int index] => _devices[index];

    public int Count => _devices.Count;

    public int CountActive()
    {
        int count = 0;
        foreach (var device in _devices)
        {
            if (device.IsActive)
            {
                count++;
            }
        }
        return count;
    }

    public void BroadcastCommand(string command)
    {
        Console.WriteLine($"  [DeviceGroup '{GroupName}'] Рассылка команды '{command}' ({_devices.Count} устройств):");
        foreach (var device in _devices)
        {
            device.ExecuteCommand(command);
        }
    }

    public List<T> ReleaseAll()
    {
        var released = new List<T>(_devices);
        _devices.Clear();
        return released;
    }

    // Обобщённый метод со своим параметром U (ограничен наследником T)
    public void MergeFrom<U>(DeviceGroup<U> other) where U : T
    {
        foreach (var device in other.ReleaseAll())
        {
            _devices.Add(device);
        }
    }
}
