#include "csv_exporter.hpp"
#include "json_repository.hpp"
#include "session_journal.hpp"
#include "task_service.hpp"
#include "timer_controller.hpp"

#include <filesystem>
#include <iostream>

int main(int argc, char** argv) {
    const std::filesystem::path dataDirectory = argc > 1 ? argv[1] : "pomodoro-data";
    pomodoro::TaskService tasks;
    pomodoro::SessionJournal journal;
    pomodoro::TimerController timer;

    auto& task = tasks.create("Подготовить UML-диаграммы", 2);
    tasks.setActive(task.id);
    timer.start(tasks.activeTaskId());
    const auto session = timer.finishCurrent();
    if (session) {
        journal.append(*session);
        tasks.incrementProgress(task.id);
    }

    pomodoro::JsonRepository repository(dataDirectory);
    repository.saveTasks(tasks.all());
    repository.saveSessions(journal.all());
    repository.saveSettings({});
    pomodoro::CsvExporter::exportSessions(dataDirectory / "sessions.csv", journal.all());

    const auto summary = journal.summarize();
    std::cout << "Completed pomodoros: " << summary.completedPomodoros
              << ", focus minutes: " << summary.focusMinutes << '\n';
    return 0;
}
