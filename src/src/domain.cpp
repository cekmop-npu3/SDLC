#include "domain.hpp"

#include <iomanip>
#include <sstream>

namespace pomodoro {

std::string toString(Phase value) {
    switch (value) {
    case Phase::Work: return "Work";
    case Phase::ShortBreak: return "ShortBreak";
    case Phase::LongBreak: return "LongBreak";
    }
    return "Unknown";
}

std::string toString(TaskStatus value) {
    switch (value) {
    case TaskStatus::Active: return "Active";
    case TaskStatus::Completed: return "Completed";
    case TaskStatus::Archived: return "Archived";
    }
    return "Unknown";
}

std::string toString(SessionStatus value) {
    return value == SessionStatus::Completed ? "Completed" : "Interrupted";
}

std::string formatDate(std::chrono::system_clock::time_point value) {
    const auto raw = std::chrono::system_clock::to_time_t(value);
    std::tm local {};
#ifdef _WIN32
    localtime_s(&local, &raw);
#else
    local = *std::localtime(&raw);
#endif
    std::ostringstream stream;
    stream << std::put_time(&local, "%Y-%m-%d");
    return stream.str();
}

} // namespace pomodoro
