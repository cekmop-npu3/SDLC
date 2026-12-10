# Pomodoro-таймер с аналитикой

Настольное C++20-приложение для работы по технике Pomodoro. Проект поддерживает фокус-сессии, локальные задачи, журнал завершённых и прерванных сессий, аналитику и экспорт CSV.

Ветка `static-modeling` создана от `system-requirements`. Она содержит CMake-прототип и статические UML-модели: классов, компонентов и развёртывания.

| Материал | Назначение |
|---|---|
| [C++20/CMake-проект](src/README.md) | Сборка, тесты и демонстрационный запуск |
| [Статическая структура](diagrams/static_modeling/README.md) | Диаграммы классов, компонентов и развёртывания |
| [SRS](srs/srs.md) | Согласованные требования |
| [SDD](sdd/sdd.md) | Описание архитектуры и статических представлений |
| [Представления дизайна](sdd/view.md) | V13–V15 с пояснениями UML-моделей |
| [ADR](adr/adr.md) | Проектные решения, включая ADR-0005 |

Сборка в Windows:

```powershell
cd src
cmake --preset windows-debug
cmake --build build/windows-debug
ctest --test-dir build/windows-debug --output-on-failure
```
