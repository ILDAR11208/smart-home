#nullable enable
using System.Numerics;

namespace SmartHome;

/// <summary>
/// Обобщённые вычисления для умного дома (.NET 7+ / C# 11+):
/// ограничение INumber<T> допускает только числовые типы.
/// </summary>
public static class SmartMath
{
    public static double CalcLoadPercent<T>(T active, T total) where T : INumber<T>
    {
        if (total == T.Zero)
        {
            throw new InvalidParameterException("общее количество (total)", "не может быть равно нулю!");
        }
        return 100.0 * double.CreateChecked(active) / double.CreateChecked(total);
    }
}
