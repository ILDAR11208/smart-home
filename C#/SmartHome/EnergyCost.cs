#nullable enable
using System;

namespace SmartHome;

/// <summary>
/// Значимый тип (readonly struct): стоимость электроэнергии в копейках.
/// Перегружает арифметические операторы (+, *) и операторы сравнения (==, !=, <, >, <=, >=)
/// поверх Equals и GetHashCode.
/// </summary>
public readonly struct EnergyCost : IEquatable<EnergyCost>, IComparable<EnergyCost>
{
    private readonly long _kopecks;

    public long Kopecks => _kopecks;

    // Аналог friend в C++ отсутствует: модификатор internal открывает доступ
    // к внутреннему представлению только классам той же сборки (проекта SmartHome).
    internal long RawKopecks => _kopecks;

    private EnergyCost(long totalKopecks)
    {
        _kopecks = totalKopecks;
    }

    public EnergyCost(long rubles, int kopecks = 0)
    {
        if (rubles < 0 || kopecks < 0 || kopecks >= 100)
        {
            throw new InvalidParameterException(
                "стоимость электроэнергии",
                "рубли должны быть >= 0, а копейки в диапазоне [0; 99]!");
        }
        _kopecks = rubles * 100 + kopecks;
    }

    // Арифметические операторы (в C# += и *= автоматически работают через + и *)
    public static EnergyCost operator +(EnergyCost left, EnergyCost right) =>
        new(left._kopecks + right._kopecks);

    public static EnergyCost operator *(EnergyCost cost, int multiplier)
    {
        if (multiplier < 0)
        {
            throw new InvalidParameterException("множитель стоимости", "не может быть отрицательным!");
        }
        return new(cost._kopecks * multiplier);
    }

    public static EnergyCost operator *(int multiplier, EnergyCost cost) =>
        cost * multiplier;

    // Операторы сравнения в C# перегружаются парами: == / !=, < / >, <= / >=
    public static bool operator ==(EnergyCost left, EnergyCost right) =>
        left._kopecks == right._kopecks;

    public static bool operator !=(EnergyCost left, EnergyCost right) =>
        !(left == right);

    public static bool operator <(EnergyCost left, EnergyCost right) =>
        left._kopecks < right._kopecks;

    public static bool operator >(EnergyCost left, EnergyCost right) =>
        left._kopecks > right._kopecks;

    public static bool operator <=(EnergyCost left, EnergyCost right) =>
        left._kopecks <= right._kopecks;

    public static bool operator >=(EnergyCost left, EnergyCost right) =>
        left._kopecks >= right._kopecks;

    public bool Equals(EnergyCost other) => this == other;

    public override bool Equals(object? obj) =>
        obj is EnergyCost other && Equals(other);

    public override int GetHashCode() => _kopecks.GetHashCode();

    public int CompareTo(EnergyCost other) => _kopecks.CompareTo(other._kopecks);

    public override string ToString()
    {
        long rub = _kopecks / 100;
        long kop = Math.Abs(_kopecks % 100);
        return $"{rub},{kop:D2} руб.";
    }
}
