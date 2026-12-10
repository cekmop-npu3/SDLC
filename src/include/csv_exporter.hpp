#pragma once

#include "domain.hpp"

#include <filesystem>
#include <vector>

namespace pomodoro {

class CsvExporter {
public:
    static void exportSessions(const std::filesystem::path& path,
                               const std::vector<Session>& sessions);
};

} // namespace pomodoro
