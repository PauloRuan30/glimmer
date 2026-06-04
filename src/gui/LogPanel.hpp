#pragma once

#include <string>
#include <vector>
#include <string_view>

namespace Glimmer::GUI {

enum class LogLevel { Info, Warning, Error };

struct LogEntry {
    std::string message;
    LogLevel level;
};

class LogPanel {
public:
    void Log(std::string_view message, LogLevel level = LogLevel::Info);
    void Draw(float x, float y, float width, float height);
    void Clear();

private:
    std::vector<LogEntry> m_entries;
};

} // namespace Glimmer::GUI