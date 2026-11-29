#nullable enable
using System;

namespace SmartHome;

/// <summary>
/// Сервис аудита внутри сборки SmartHome.
/// Демонстрирует аналог дружественной функции C++ в C# — доступ к internal-члену RawKopecks,
/// который скрыт от внешнего кода (других сборок), но виден всем классам текущей сборки.
/// </summary>
public static class AuditReporter
{
    public static void PrintInternalAudit(EnergyCost cost, string label)
    {
        Console.WriteLine($"  [AuditReporter / internal] '{label}': {cost} (внутреннее значение: {cost.RawKopecks} коп.)");
    }
}
