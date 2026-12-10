#pragma once

#include "domain.hpp"

#include <optional>

namespace pomodoro {

class TimerController {
public:
    explicit TimerController(Settings settings = {});

    bool start(std::optional<int> taskId);
    bool pause();
    bool resume();
    void reset();
    [[nodiscard]] std::optional<Session> finishCurrent();
    [[nodiscard]] std::optional<Session> interrupt(std::optional<std::string> reason);

    [[nodiscard]] TimerState state() const noexcept;
    [[nodiscard]] Phase phase() const noexcept;
    [[nodiscard]] int remainingMinutes() const noexcept;

private:
    [[nodiscard]] int durationFor(Phase phase) const noexcept;
    void advancePhase();

    Settings settings_;
    TimerState state_ {TimerState::Idle};
    Phase phase_ {Phase::Work};
    int remainingMinutes_ {0};
    int completedWorkSessions_ {0};
    std::optional<int> activeTaskId_;
};

} // namespace pomodoro
