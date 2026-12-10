# Pomodoro-таймер с аналитикой

Собираемый C++20-прототип основной логики приложения. Реализованы задачи, конечный автомат Pomodoro, журнал завершённых и прерванных сессий, расчёт итогов, локальная JSON-выгрузка и CSV-экспорт.

## Сборка в Windows

```powershell
cd src
cmake --preset windows-debug
cmake --build build/windows-debug
ctest --test-dir build/windows-debug --output-on-failure
.\build\windows-debug\pomodoro_cli.exe .\build\demo-data
```

CLI создаёт демонстрационную фокус-сессию и сохраняет `tasks.json`, `sessions.json`, `settings.json` и `sessions.csv` в указанном каталоге.
