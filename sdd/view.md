# Представления дизайна — Pomodoro-таймер с аналитикой

Версия 2.2. Документ дополняет [SDD](sdd.md) и содержит статические представления, подготовленные в лабораторной работе №6.

## Оглавление

- [V13 — диаграмма классов](#v13--диаграмма-классов)
- [V14 — диаграмма компонентов](#v14--диаграмма-компонентов)
- [V15 — диаграмма развёртывания](#v15--диаграмма-развёртывания)

<a id="v13"></a>
## V13 — диаграмма классов

**Viewpoint:** Logical, Information, Responsibility.

![Диаграмма классов Pomodoro-таймера](../diagrams/static_modeling/class.png)

*Приложение А. [SVG](../diagrams/static_modeling/class.svg), [текст UML](../diagrams/static_modeling/sources/class.puml), редактируемый Visio — `D:\test2\visio2\Диаграмма классов Pomodoro.vsdx`.*

`MainWindow` остаётся границей GUI и не реализует бизнес-правила. `TimerController` управляет автоматом `Idle`/`Running`/`Paused`, создаёт сессии и определяет следующую фазу. `TaskService` отвечает за задачи и их прогресс. `SessionJournal` хранит записи, а `AnalyticsService` и `CsvExporter` потребляют одни и те же записи, поэтому итоги аналитики и выгрузки не расходятся. `JsonRepository` инкапсулирует запись `tasks.json`, `sessions.json` и `settings.json`.

Связи на диаграмме показывают зависимости контроллеров от сервисов, композицию журнала с записями `Session`, а также использование перечислений для исключения произвольных строковых состояний. Модель соответствует REQ-FUNC-001–012, SYS-ARCH-001, SYS-STORE-001 и ADR-0005.

<a id="v14"></a>
## V14 — диаграмма компонентов

**Viewpoint:** Component, Interface, Dependency.

![Диаграмма компонентов Pomodoro-таймера](../diagrams/static_modeling/component.png)

*Приложение Б. [SVG](../diagrams/static_modeling/component.svg), [текст UML](../diagrams/static_modeling/sources/component.puml), редактируемый Visio — `D:\test2\visio2\Диаграмма компонентов Pomodoro.vsdx`.*

Клиентская подсистема WinAPI содержит представления таймера, задач, аналитики и настроек. Локальное ядро C++20 предоставляет операции управления фазой, задачами и статистикой. Контракт `IStorage` отделяет прикладные компоненты от формата файлов; `JsonRepository` выполняет фактическую JSON-запись. Системное уведомление передаётся через Windows API, а не через внешний сервер. Это гарантирует, что персональные данные не покидают компьютер пользователя.

<a id="v15"></a>
## V15 — диаграмма развёртывания

**Viewpoint:** Physical, Deployment, Resources.

![Диаграмма развёртывания Pomodoro-таймера](../diagrams/static_modeling/deployment.png)

*Приложение В. [SVG](../diagrams/static_modeling/deployment.svg), [текст UML](../diagrams/static_modeling/sources/deployment.puml), редактируемый Visio — `D:\test2\visio2\Диаграмма развёртывания Pomodoro.vsdx`.*

На ПК пользователя запускается `pomodoro.exe` в среде WinAPI/C++20. Локальная файловая система хранит данные приложения и результаты CSV-экспорта; она не является отдельным сервером. `pomodoro-core.dll` содержит прикладную логику, сборка выполняется CMake. Взаимодействие с Windows Notification Center ограничивается показом уведомления о смене фазы. Диаграмма подтверждает отсутствие сетевого хранилища и внешнего таск-трекера в MVP.
