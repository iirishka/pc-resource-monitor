#include "ProcessTableCollector.hpp"
#include "ProcUtils.hpp"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <pwd.h>
#include <sstream>
#include <unistd.h>
#include <vector>
#include <limits>

ProcessTableCollector::ProcessTableCollector()
{
    clockTicks_ = sysconf(_SC_CLK_TCK);
    pageSize_ = sysconf(_SC_PAGESIZE);
    cpuCount_ = sysconf(_SC_NPROCESSORS_ONLN);

    if (clockTicks_ <= 0)
        clockTicks_ = 100;

    if (pageSize_ <= 0)
        pageSize_ = 4096;

    if (cpuCount_ <= 0)
        cpuCount_ = 1;
}

std::string ProcessTableCollector::name() const { return "processes"; }

nlohmann::json ProcessTableCollector::collect()
{
    nlohmann::json processes = nlohmann::json::array();

    const auto totalCpuTime = readTotalCpuTime();
    const auto totalMemoryKiB = readTotalMemoryKiB();

    std::unordered_map<int, std::uint64_t> currentProcessTimes;

    for (const auto& entry : std::filesystem::directory_iterator("/proc"))
    {
        if (!entry.is_directory())
            continue;

        const std::string directoryName = entry.path().filename().string();

        if (!isProcessDirectory(directoryName))
            continue;

        const auto processJson = collectProcess(
            entry.path(),
            totalCpuTime,
            totalMemoryKiB,
            currentProcessTimes
        );

        if (processJson.has_value())
            processes.push_back(processJson.value());
    }

    std::sort(processes.begin(), processes.end(),
        [](const nlohmann::json& left, const nlohmann::json& right)
        {
            const double leftCpu = left.value("cpuPercent", 0.0);
            const double rightCpu = right.value("cpuPercent", 0.0);

            if (leftCpu != rightCpu)
                return leftCpu > rightCpu;

            const double leftMemory = left.value("memoryPercent", 0.0);
            const double rightMemory = right.value("memoryPercent", 0.0);

            if (leftMemory != rightMemory)
                return leftMemory > rightMemory;

            return left.value("pid", 0) < right.value("pid", 0);
        }
    );

    previousProcessTimes_ = std::move(currentProcessTimes);

    if (totalCpuTime.has_value())
        previousTotalCpuTime_ = totalCpuTime.value();

    return processes;
}

std::optional<nlohmann::json> ProcessTableCollector::collectProcess(const std::filesystem::path& processPath,
    const std::optional<std::uint64_t>& totalCpuTime, const std::optional<std::uint64_t>& totalMemoryKiB,
    std::unordered_map<int, std::uint64_t>& currentProcessTimes) const
{
    const auto stat = readProcessStat(processPath / "stat");
    if (!stat.has_value())
        return std::nullopt;

    currentProcessTimes[stat->pid] = stat->cpuTimeTicks;
    const auto uid = readUid(processPath / "status");

    std::string user = "";
    if (uid.has_value())
        user = readUserName(uid.value());

    const std::uint64_t sharedMemoryKiB = readSharedMemoryKiB(processPath / "statm");

    double cpuPercent = 0.0;

    if (totalCpuTime.has_value())
        cpuPercent = calculateCpuPercent(stat->pid, stat->cpuTimeTicks, totalCpuTime.value());

    double memoryPercent = 0.0;

    if (totalMemoryKiB.has_value())
        memoryPercent = calculateMemoryPercent(stat->residentMemoryKiB, totalMemoryKiB.value());

    return nlohmann::json{
        {"pid", stat->pid},
        {"user", user},
        {"priority", std::to_string(stat->priority)},
        {"nice", std::to_string(stat->nice)},
        {"virtualMemory", stat->virtualMemoryKiB},
        {"residentMemory", stat->residentMemoryKiB},
        {"sharedMemory", sharedMemoryKiB},
        {"state", std::string(1, stat->state)},
        {"cpuPercent", roundToOneDecimal(cpuPercent)},
        {"memoryPercent", roundToOneDecimal(memoryPercent)},
        {"time", formatProcessTime(stat->cpuTimeTicks)},
        {"command", stat->command}
    };
}

std::optional<ProcessTableCollector::StProcessStat> ProcessTableCollector::readProcessStat(
    const std::filesystem::path& statPath) const
{
    std::ifstream file(statPath);

    if (!file.is_open())
        return std::nullopt;

    std::string line;
    std::getline(file, line);

    const std::size_t openBracketPosition = line.find('(');
    const std::size_t closeBracketPosition = line.rfind(')');

    if (openBracketPosition == std::string::npos || closeBracketPosition == std::string::npos)
        return std::nullopt;

    if (closeBracketPosition <= openBracketPosition)
        return std::nullopt;

    StProcessStat stat;

    try
    {
        stat.pid = std::stoi(line.substr(0, openBracketPosition - 1));
    }
    catch (...)
    {
        return std::nullopt;
    }

    stat.command = line.substr(openBracketPosition + 1, closeBracketPosition - openBracketPosition - 1);

    std::istringstream stream(line.substr(closeBracketPosition + 2));

    stream >> stat.state;

    std::vector<std::string> fields;
    std::string field;

    while (stream >> field)
        fields.push_back(field);

    if (fields.size() < 21)
        return std::nullopt;

    try
    {
        const std::uint64_t userTimeTicks = std::stoull(fields[10]);
        const std::uint64_t systemTimeTicks = std::stoull(fields[11]);
        const std::uint64_t virtualMemoryBytes = std::stoull(fields[19]);
        const std::uint64_t residentPages = std::stoull(fields[20]);

        stat.cpuTimeTicks = userTimeTicks + systemTimeTicks;
        stat.priority = std::stoi(fields[14]);
        stat.nice = std::stoi(fields[15]);
        stat.virtualMemoryKiB = virtualMemoryBytes / 1024;
        stat.residentMemoryKiB = pagesToKiB(residentPages, pageSize_);
    }
    catch (...)
    {
        return std::nullopt;
    }

    return stat;
}

std::optional<std::uint64_t> ProcessTableCollector::readTotalCpuTime() const
{
    std::ifstream file("/proc/stat");

    if (!file.is_open())
        return std::nullopt;

    std::string line;
    std::getline(file, line);

    std::istringstream stream(line);

    std::string label;
    stream >> label;

    if (label != "cpu")
        return std::nullopt;

    std::uint64_t user = 0;
    std::uint64_t nice = 0;
    std::uint64_t system = 0;
    std::uint64_t idle = 0;
    std::uint64_t iowait = 0;
    std::uint64_t irq = 0;
    std::uint64_t softirq = 0;
    std::uint64_t steal = 0;

    stream >> user >> nice >> system >> idle >> iowait >> irq >> softirq >> steal;

    if (stream.fail())
        return std::nullopt;

    return user + nice + system + idle + iowait + irq + softirq + steal;
}

std::optional<std::uint64_t> ProcessTableCollector::readTotalMemoryKiB() const
{
    std::ifstream file("/proc/meminfo");

    if (!file.is_open())
        return std::nullopt;

    std::string title;
    std::uint64_t value = 0;

    while (file >> title >> value)
    {
        file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (title == "MemTotal:")
            return value;
    }

    return std::nullopt;
}

std::optional<std::uint64_t> ProcessTableCollector::readUid(const std::filesystem::path& statusPath) const
{
    std::ifstream file(statusPath);

    if (!file.is_open())
        return std::nullopt;

    std::string line;

    while (std::getline(file, line))
    {
        if (line.rfind("Uid:", 0) != 0)
            continue;

        std::istringstream stream(line.substr(4));

        std::uint64_t uid = 0;
        stream >> uid;

        if (stream.fail())
            return std::nullopt;

        return uid;
    }

    return std::nullopt;
}

std::uint64_t ProcessTableCollector::readSharedMemoryKiB(const std::filesystem::path& statmPath) const
{
    std::ifstream file(statmPath);

    if (!file.is_open())
        return 0;

    std::uint64_t size = 0;
    std::uint64_t resident = 0;
    std::uint64_t shared = 0;

    file >> size >> resident >> shared;

    if (file.fail())
        return 0;

    return shared * static_cast<std::uint64_t>(pageSize_) / 1024;
}

std::string ProcessTableCollector::readUserName(std::uint64_t uid) const
{
    passwd* userInfo = getpwuid(static_cast<uid_t>(uid));

    if (userInfo == nullptr)
        return std::to_string(uid);

    return userInfo->pw_name;
}

std::string ProcessTableCollector::formatProcessTime(std::uint64_t processTime) const
{
    const double seconds = static_cast<double>(processTime) / static_cast<double>(clockTicks_);

    const std::uint64_t totalCentiseconds = static_cast<std::uint64_t>(seconds * 100.0);
    const std::uint64_t minutes = totalCentiseconds / 6000;
    const std::uint64_t secondPart = (totalCentiseconds / 100) % 60;
    const std::uint64_t centiseconds = totalCentiseconds % 100;

    std::ostringstream stream;

    stream << minutes << ":"
           << std::setw(2) << std::setfill('0') << secondPart << "."
           << std::setw(2) << std::setfill('0') << centiseconds;

    return stream.str();
}

double ProcessTableCollector::calculateCpuPercent(int pid, std::uint64_t processTime, std::uint64_t totalCpuTime) const
{
    if (!previousTotalCpuTime_.has_value())
        return 0.0;

    if (totalCpuTime <= previousTotalCpuTime_.value())
        return 0.0;

    const auto previousProcessTime = previousProcessTimes_.find(pid);

    if (previousProcessTime == previousProcessTimes_.end())
        return 0.0;

    if (processTime < previousProcessTime->second)
        return 0.0;

    const std::uint64_t processDelta = processTime - previousProcessTime->second;
    const std::uint64_t totalDelta = totalCpuTime - previousTotalCpuTime_.value();

    return static_cast<double>(processDelta) * static_cast<double>(cpuCount_)
    * 100.0 / static_cast<double>(totalDelta);
}

double ProcessTableCollector::calculateMemoryPercent(std::uint64_t residentMemoryKiB,
    std::uint64_t totalMemoryKiB) const
{
    if (totalMemoryKiB == 0)
        return 0.0;

    return static_cast<double>(residentMemoryKiB) * 100.0 / static_cast<double>(totalMemoryKiB);
}
