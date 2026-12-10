#include "session_journal.hpp"

namespace pomodoro {

void SessionJournal::append(Session session) {
    session.id = nextId_++;
    sessions_.push_back(std::move(session));
}

std::vector<Session> SessionJournal::filter(std::optional<SessionStatus> status,
                                             std::optional<int> taskId) const {
    std::vector<Session> result;
    for (const auto& session : sessions_) {
        if (status && session.status != *status) continue;
        if (taskId && session.taskId != taskId) continue;
        result.push_back(session);
    }
    return result;
}

AnalyticsSummary SessionJournal::summarize(std::optional<int> taskId) const {
    AnalyticsSummary summary;
    for (const auto& session : filter(std::nullopt, taskId)) {
        if (session.status == SessionStatus::Interrupted) {
            ++summary.interruptedSessions;
        } else if (session.phase == Phase::Work) {
            ++summary.completedPomodoros;
            summary.focusMinutes += session.durationMinutes;
        }
    }
    return summary;
}

const std::vector<Session>& SessionJournal::all() const noexcept { return sessions_; }

} // namespace pomodoro
