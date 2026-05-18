#include "GeneralInfoCollector.hpp"

#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <utmpx.h>

std::string GeneralInfoCollector::name() const { return "general"; }

nlohmann::json GeneralInfoCollector::collect()
{
    nlohmann::json json;

    json["time"] = readCurrentTime();
    json["uptime"] = readUptime();
    json["users"] = readUsersCount();
    json["loadAverage"] = readLoadAverage();

    return json;
}

std::string GeneralInfoCollector::readCurrentTime() const
{
    auto now = std::chrono::system_clock::now();
    std::time_t time = std::chrono::system_clock::to_time_t(now);

    std::tm localTime{};
    localtime_r(&time, &localTime);

    std::ostringstream stream;
    stream << std::put_time(&localTime, "%H:%M:%S");

    return stream.str();
}


std::string GeneralInfoCollector::formatUptime(std::uint64_t uptime) const
{
    std::uint64_t seconds = uptime % 60;
    uptime /= 60;

    std::uint64_t minutes = uptime % 60;
    uptime /= 60;

    std::uint64_t hours = uptime % 24;
    uptime /= 24;

    std::uint64_t days = uptime;

    std::ostringstream out;

    out << days << ":"
        << std::setfill('0')
        << std::setw(2) << hours << ":"
        << std::setw(2) << minutes << ":"
        << std::setw(2) << seconds;

    return out.str();
}

std::string GeneralInfoCollector::readUptime() const
{
    std::ifstream file("/proc/uptime");

    double uptime = 0.0;
    file >> uptime;

    file.close();

    std::string uptimeStr = formatUptime(static_cast<std::uint64_t>(uptime));

    return uptimeStr;
}

nlohmann::json GeneralInfoCollector::readLoadAverage() const
{
    std::ifstream file("/proc/loadavg");

    double oneMinute = 0.0;
    double fiveMinutes = 0.0;
    double fifteenMinutes = 0.0;

    file >> oneMinute >> fiveMinutes >> fifteenMinutes;

    return nlohmann::json::array({
        oneMinute,
        fiveMinutes,
        fifteenMinutes
    });
}

int GeneralInfoCollector::readUsersCount() const
{
    int usersCount = 0;

    setutxent();

    utmpx *entry = nullptr;

    while ((entry = getutxent()) != nullptr)
        if (entry->ut_type == USER_PROCESS)
            ++usersCount;

    endutxent();

    return usersCount;
}