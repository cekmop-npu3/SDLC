#include "task_service.hpp"

#include <algorithm>

namespace pomodoro {

Task& TaskService::create(std::string title, int plannedPomodoros) {
    tasks_.push_back({nextId_++, std::move(title), TaskStatus::Active,
                      std::max(0, plannedPomodoros), 0});
    return tasks_.back();
}

bool TaskService::complete(int taskId) {
    auto* task = const_cast<Task*>(find(taskId));
    if (!task) return false;
    task->status = TaskStatus::Completed;
    if (activeTaskId_ == taskId) clearActive();
    return true;
}

bool TaskService::remove(int taskId) {
    const auto oldSize = tasks_.size();
    std::erase_if(tasks_, [taskId](const Task& task) { return task.id == taskId; });
    if (activeTaskId_ == taskId) clearActive();
    return tasks_.size() != oldSize;
}

bool TaskService::setActive(int taskId) {
    const auto* task = find(taskId);
    if (!task || task->status != TaskStatus::Active) return false;
    activeTaskId_ = taskId;
    return true;
}

void TaskService::clearActive() { activeTaskId_.reset(); }

void TaskService::incrementProgress(int taskId) {
    auto* task = const_cast<Task*>(find(taskId));
    if (task && task->status == TaskStatus::Active) ++task->completedPomodoros;
}

const std::vector<Task>& TaskService::all() const noexcept { return tasks_; }
std::optional<int> TaskService::activeTaskId() const noexcept { return activeTaskId_; }

const Task* TaskService::find(int taskId) const noexcept {
    const auto it = std::find_if(tasks_.begin(), tasks_.end(),
        [taskId](const Task& task) { return task.id == taskId; });
    return it == tasks_.end() ? nullptr : &*it;
}

} // namespace pomodoro
