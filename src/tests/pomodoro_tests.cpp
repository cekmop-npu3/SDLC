#include "session_journal.hpp"
#include "task_service.hpp"
#include "timer_controller.hpp"

#include <cassert>

int main() {
    pomodoro::TaskService tasks;
    const auto& task = tasks.create("Тестовая задача", 2);
    assert(tasks.setActive(task.id));

    pomodoro::TimerController timer({1, 1, 2, 2, 4});
    assert(timer.start(tasks.activeTaskId()));
    assert(timer.pause());
    assert(timer.resume());
    const auto completed = timer.finishCurrent();
    assert(completed.has_value());
    assert(completed->phase == pomodoro::Phase::Work);
    assert(timer.phase() == pomodoro::Phase::ShortBreak);

    pomodoro::SessionJournal journal;
    journal.append(*completed);
    tasks.incrementProgress(task.id);
    const auto summary = journal.summarize(task.id);
    assert(summary.completedPomodoros == 1);
    assert(summary.focusMinutes == 1);
    return 0;
}
