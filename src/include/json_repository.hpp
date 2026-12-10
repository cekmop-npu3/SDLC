#pragma once

#include "domain.hpp"

#include <filesystem>
#include <vector>

namespace pomodoro {

class JsonRepository {
public:
    explicit JsonRepository(std::filesystem::path dataDirectory);
    void saveTasks(const std::vector<Task>& tasks) const;
    void saveSessions(const std::vector<Session>& sessions) const;
    void saveSettings(const Settings& settings) const;

private:
    std::filesystem::path directory_;
    static std::string escape(const std::string& value);
    static void atomicWrite(const std::filesystem::path& path, const std::string& content);
};

} // namespace pomodoro
