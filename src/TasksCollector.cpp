#include "TasksCollector.hpp"
#include "ProcUtils.hpp"

#include <cctype>
#include <fstream>

std::string TasksCollector::name() const { return "tasks"; }

nlohmann::json TasksCollector::collect()
{
    int total = 0;
    int running = 0;
    int sleeping = 0;
    int stopped = 0;
    int zombie = 0;
    
    for (const auto& entry : std::filesystem::directory_iterator("/proc"))
    {
        if (!entry.is_directory())
            continue;

        const std::string directoryName = entry.path().filename().string();

        if (!isProcessDirectory(directoryName))
            continue;

        const std::filesystem::path statePath = entry.path() / "stat";
        const std::optional<char> state = readProcessState(statePath);

        if (!state.has_value())
            continue;

        ++total;

        switch (state.value())
        {
            case 'R':
                ++running;
                break;

            case 'S':
            case 'D':
            case 'I':
                ++sleeping;
                break;

            case 'T':
            case 't':
                ++stopped;
                break;

            case 'Z':
                ++zombie;
                break;

            default:
                break;
        }
    }

    return {
        {"total", total},
        {"running", running},
        {"sleeping", sleeping},
        {"stopped", stopped},
        {"zombie", zombie}
    };
}

std::optional<char> TasksCollector::readProcessState(const std::filesystem::path& statePath) const
{
    std::ifstream file(statePath);

    if (!file.is_open())
        return std::nullopt;

    std::string line;
    std::getline(file, line);

    const std::size_t closingBracketPosition = line.rfind(')');

    if (closingBracketPosition == std::string::npos)
        return std::nullopt;

    const std::size_t statePosition = closingBracketPosition + 2;

    if (statePosition >= line.size())
        return std::nullopt;

    return line[statePosition];
}