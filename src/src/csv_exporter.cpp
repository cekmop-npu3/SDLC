#include "csv_exporter.hpp"

#include <fstream>
#include <stdexcept>

namespace pomodoro {
namespace {
std::string csvCell(std::string value) {
    for (char& ch : value) if (ch == '"') ch = '\'';
    return '"' + value + '"';
}
}

void CsvExporter::exportSessions(const std::filesystem::path& path,
                                 const std::vector<Session>& sessions) {
    std::ofstream out(path, std::ios::binary);
    if (!out) throw std::runtime_error("Cannot create CSV file");
    out << "\xEF\xBB\xBF" "date,task_id,status,phase,duration_minutes,interruption_reason\n";
    for (const auto& session : sessions) {
        out << csvCell(formatDate(session.startedAt)) << ','
            << (session.taskId ? std::to_string(*session.taskId) : "") << ','
            << csvCell(toString(session.status)) << ','
            << csvCell(toString(session.phase)) << ',' << session.durationMinutes << ','
            << csvCell(session.interruptionReason.value_or("")) << '\n';
    }
}

} // namespace pomodoro
