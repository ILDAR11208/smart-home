# Smart Home — C# (Лабораторная работа № 7: Коллекции, LINQ и лямбда-выражения)

**Предметная область:** Умный дом (вариант 100)  
**Выполнил:** Тухватуллин И. Ф., группа ПИ-51  
**Целевая платформа:** .NET 8.0

## Состав файлов
- `SmartAnalytics.cs` — `EnergyCost[]`, `record DeviceEvent`, `abstract record AutomationAction` (аналог `std::variant`), `TotalEnergyCost(ReadOnlySpan<EnergyCost>)`, `AutomationMonitor`, `TariffCalculator` (`Func<int, EnergyCost>`), обобщённый метод `PrintAll<T>`.
- `Program.cs` — демонстрация коллекций (`T[]`, `List<T>`, `LinkedList<T>`, `SortedDictionary<TKey, TValue>`, `ReadOnlySpan<T>`), LINQ и методов коллекций (`MinBy`, `MaxBy`, `Find`, `Contains`, `IndexOf`, `Where`, `Select`, `ToList`, `RemoveAll`, `Sort`, `OrderBy`, `Any`), захвата переменных и `switch` по `abstract record`.
- Иерархия из ЛР 4–6 (`BaseDevice`, `TemperatureSensor`, `MotionSensor`, `PassiveDisplay`, `EnergyCost`, `SmartHub`, `Room`, `Exceptions`, `IControllable`, `ISecurityPolicy`).

## Сборка и запуск из командной строки

### Через .NET SDK
```bash
cd C#/SmartHome
dotnet build
dotnet run
```

### Через Roslyn csc + .NET 8 Runtime (если SDK не установлен)
```powershell
$refs = (Get-ChildItem "C:\Program Files\dotnet\shared\Microsoft.NETCore.App\8.0.21\System.*.dll" | Where-Object { $_.Name -notmatch '\.Native\.dll$' } | ForEach-Object { "/r:$($_.FullName)" })
$refs += "/r:C:\Program Files\dotnet\shared\Microsoft.NETCore.App\8.0.21\netstandard.dll"
& "C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\Roslyn\csc.exe" -nologo -nostdlib -noconfig -langversion:12 -nullable:enable -out:SmartHome.dll $refs *.cs
dotnet SmartHome.dll
```
