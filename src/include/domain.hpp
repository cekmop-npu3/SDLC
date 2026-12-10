#pragma once

#include <chrono>
#include <optional>
#include <string>
#include <vector>

namespace pomodoro {

enum class Phase { Work, ShortBreak, LongBreak };
enum class TimerState { Idle, Running, Paused };
enum class TaskStatus { Active, Completed, Archived };
enum class SessionStatus { Completed, Interrupted };

struct Settings {
    int workMinutes {25};
    int shortBreakMinutes {5};
    int longBreakMinutes {15};
    int longBreakInterval {4};
    int dailyGoal {8};
};

struct Task {
    int id {};
    std::string title;
    TaskStatus status {TaskStatus::Active};
    int plannedPomodoros {};
    int completedPomodoros {};
};

struct Session {
    int id {};
    std::chrono::system_clock::time_point startedAt;
    int durationMinutes {};
    Phase phase {Phase::Work};
    std::optional<int> taskId;
    SessionStatus status {SessionStatus::Completed};
    std::optional<std::string> interruptionReason;
};

struct AnalyticsSummary {
    int completedPomodoros {};
    int focusMinutes {};
    int interruptedSessions {};
};

std::string toString(Phase value);
std::string toString(TaskStatus value);
std::string toString(SessionStatus value);
std::string formatDate(std::chrono::system_clock::time_point value);

} // namespace pomodoro
