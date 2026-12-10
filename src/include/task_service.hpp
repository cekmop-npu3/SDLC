#pragma once

#include "domain.hpp"

#include <optional>
#include <string>
#include <vector>

namespace pomodoro {

class TaskService {
public:
    Task& create(std::string title, int plannedPomodoros);
    bool complete(int taskId);
    bool remove(int taskId);
    bool setActive(int taskId);
    void clearActive();
    void incrementProgress(int taskId);

    [[nodiscard]] const std::vector<Task>& all() const noexcept;
    [[nodiscard]] std::optional<int> activeTaskId() const noexcept;
    [[nodiscard]] const Task* find(int taskId) const noexcept;

private:
    int nextId_ {1};
    std::vector<Task> tasks_;
    std::optional<int> activeTaskId_;
};

} // namespace pomodoro
