#pragma once

#include "domain.hpp"

#include <optional>
#include <vector>

namespace pomodoro {

class SessionJournal {
public:
    void append(Session session);
    [[nodiscard]] std::vector<Session> filter(
        std::optional<SessionStatus> status = std::nullopt,
        std::optional<int> taskId = std::nullopt) const;
    [[nodiscard]] AnalyticsSummary summarize(
        std::optional<int> taskId = std::nullopt) const;
    [[nodiscard]] const std::vector<Session>& all() const noexcept;

private:
    int nextId_ {1};
    std::vector<Session> sessions_;
};

} // namespace pomodoro
