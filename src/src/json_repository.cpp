#include "json_repository.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace pomodoro {

JsonRepository::JsonRepository(std::filesystem::path dataDirectory)
    : directory_(std::move(dataDirectory)) {
    std::filesystem::create_directories(directory_);
}

void JsonRepository::saveTasks(const std::vector<Task>& tasks) const {
    std::ostringstream out;
    out << "[\n";
    for (std::size_t i = 0; i < tasks.size(); ++i) {
        const auto& task = tasks[i];
        out << "  {\"id\":" << task.id << ",\"title\":\"" << escape(task.title)
            << "\",\"status\":\"" << toString(task.status) << "\",\"plannedPomodoros\":"
            << task.plannedPomodoros << ",\"completedPomodoros\":" << task.completedPomodoros << "}";
        if (i + 1 != tasks.size()) out << ',';
        out << '\n';
    }
    out << "]\n";
    atomicWrite(directory_ / "tasks.json", out.str());
}

void JsonRepository::saveSessions(const std::vector<Session>& sessions) const {
    std::ostringstream out;
    out << "[\n";
    for (std::size_t i = 0; i < sessions.size(); ++i) {
        const auto& session = sessions[i];
        out << "  {\"id\":" << session.id << ",\"date\":\"" << formatDate(session.startedAt)
            << "\",\"durationMinutes\":" << session.durationMinutes << ",\"phase\":\""
            << toString(session.phase) << "\",\"status\":\"" << toString(session.status) << "\"";
        if (session.taskId) out << ",\"taskId\":" << *session.taskId;
        if (session.interruptionReason) out << ",\"interruptionReason\":\"" << escape(*session.interruptionReason) << "\"";
        out << '}';
        if (i + 1 != sessions.size()) out << ',';
        out << '\n';
    }
    out << "]\n";
    atomicWrite(directory_ / "sessions.json", out.str());
}

void JsonRepository::saveSettings(const Settings& settings) const {
    std::ostringstream out;
    out << "{\"workMinutes\":" << settings.workMinutes
        << ",\"shortBreakMinutes\":" << settings.shortBreakMinutes
        << ",\"longBreakMinutes\":" << settings.longBreakMinutes
        << ",\"longBreakInterval\":" << settings.longBreakInterval
        << ",\"dailyGoal\":" << settings.dailyGoal << "}\n";
    atomicWrite(directory_ / "settings.json", out.str());
}

std::string JsonRepository::escape(const std::string& value) {
    std::string result;
    for (const char ch : value) {
        if (ch == '"' || ch == '\\') result += '\\';
        result += ch;
    }
    return result;
}

void JsonRepository::atomicWrite(const std::filesystem::path& path, const std::string& content) {
    const auto temporary = path.string() + ".tmp";
    { std::ofstream out(temporary, std::ios::binary); if (!out) throw std::runtime_error("Cannot write JSON file"); out << content; }
    std::filesystem::rename(temporary, path);
}

} // namespace pomodoro
