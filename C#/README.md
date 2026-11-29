# Smart Home — C# (Лабораторная работа № 6: Статический полиморфизм)

**Предметная область:** Умный дом (вариант 100)  
**Выполнил:** Тухватуллин И. Ф., группа ПИ-51  
**Целевая платформа:** .NET 8.0 (требуется .NET 7+ для `INumber<T>`)

## Состав файлов
- `EnergyCost.cs` — `readonly struct EnergyCost` с перегрузкой `+`, `*`, `==`, `!=`, `<`, `>`, `<=`, `>=`, `Equals`, `GetHashCode`, `CompareTo`, `ToString` и `internal` доступом `RawKopecks`.
- `AuditReporter.cs` — демонстрация `internal` доступа (ближайший аналог `friend` в пределах сборки).
- `SmartMath.cs` — обобщённый метод `CalcLoadPercent<T>` с ограничением `where T : INumber<T>`.
- `DeviceGroup.cs` — обобщённый класс `DeviceGroup<T>` (`where T : IControllable`) с индексатором и обобщённым методом `MergeFrom<U>`.
- `TemperatureSensor.cs` — перегрузка `==` и `!=` поверх `Equals` и `GetHashCode`.
- `SmartHub.cs` — перегруженные методы `FindDevice` и `RaiseAlarm`.
- `Program.cs` — демонстрационная программа.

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
& "C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\Roslyn\csc.exe" -nologo -nostdlib -noconfig -langversion:12 -out:SmartHome.dll $refs *.cs
dotnet SmartHome.dll
```
