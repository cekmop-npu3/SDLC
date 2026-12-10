#include "timer_controller.hpp"

namespace pomodoro {

TimerController::TimerController(Settings settings) : settings_(settings) {
    remainingMinutes_ = durationFor(phase_);
}

bool TimerController::start(std::optional<int> taskId) {
    if (state_ != TimerState::Idle) return false;
    activeTaskId_ = taskId;
    remainingMinutes_ = durationFor(phase_);
    state_ = TimerState::Running;
    return true;
}

bool TimerController::pause() {
    if (state_ != TimerState::Running) return false;
    state_ = TimerState::Paused;
    return true;
}

bool TimerController::resume() {
    if (state_ != TimerState::Paused) return false;
    state_ = TimerState::Running;
    return true;
}

void TimerController::reset() {
    state_ = TimerState::Idle;
    activeTaskId_.reset();
    remainingMinutes_ = durationFor(phase_);
}

std::optional<Session> TimerController::finishCurrent() {
    if (state_ != TimerState::Running && state_ != TimerState::Paused) return std::nullopt;
    const Session completed {0, std::chrono::system_clock::now(), durationFor(phase_),
                             phase_, activeTaskId_, SessionStatus::Completed, std::nullopt};
    if (phase_ == Phase::Work) ++completedWorkSessions_;
    advancePhase();
    state_ = TimerState::Idle;
    activeTaskId_.reset();
    remainingMinutes_ = durationFor(phase_);
    return completed;
}

std::optional<Session> TimerController::interrupt(std::optional<std::string> reason) {
    if (state_ != TimerState::Running && state_ != TimerState::Paused) return std::nullopt;
    const Session interrupted {0, std::chrono::system_clock::now(),
                                durationFor(phase_) - remainingMinutes_, phase_, activeTaskId_,
                                SessionStatus::Interrupted, std::move(reason)};
    state_ = TimerState::Idle;
    activeTaskId_.reset();
    remainingMinutes_ = durationFor(phase_);
    return interrupted;
}

TimerState TimerController::state() const noexcept { return state_; }
Phase TimerController::phase() const noexcept { return phase_; }
int TimerController::remainingMinutes() const noexcept { return remainingMinutes_; }

int TimerController::durationFor(Phase phase) const noexcept {
    switch (phase) {
    case Phase::Work: return settings_.workMinutes;
    case Phase::ShortBreak: return settings_.shortBreakMinutes;
    case Phase::LongBreak: return settings_.longBreakMinutes;
    }
    return 0;
}

void TimerController::advancePhase() {
    if (phase_ != Phase::Work) { phase_ = Phase::Work; return; }
    phase_ = (completedWorkSessions_ % settings_.longBreakInterval == 0)
        ? Phase::LongBreak : Phase::ShortBreak;
}

} // namespace pomodoro
