#include "CpuCollector.hpp"
#include "ProcUtils.hpp"

#include <fstream>

std::string CpuCollector::name() const { return "cpu"; }

nlohmann::json CpuCollector::collect()
{
    const std::optional<StCpuTimes> curTimes = readStCpuTimes();

    if (!curTimes.has_value())
        return makeEmptyResult();

    if (!previousTimes_.has_value())
    {
        previousTimes_ = curTimes.value();
        return makeEmptyResult();
    }

    nlohmann::json result = calculatePercentages(previousTimes_.value(), curTimes.value());

    previousTimes_ = curTimes.value();

    return result;
}

std::uint64_t CpuCollector::StCpuTimes::total() const
{
    return user + nice + system + idle + iowait + hi + si + steal;
}

std::optional<CpuCollector::StCpuTimes> CpuCollector::readStCpuTimes() const
{
    std::ifstream file("/proc/stat");

    if (!file.is_open())
        return std::nullopt;

    std::string line;
    std::getline(file, line);

    std::istringstream stream(line);

    std::string label;
    StCpuTimes times;

    stream >> label;

    if (label != "cpu")
        return std::nullopt;

    stream >> times.user
           >> times.nice
           >> times.system
           >> times.idle
           >> times.iowait
           >> times.hi
           >> times.si
           >> times.steal;

    if (stream.fail())
        return std::nullopt;

    return times;   
}

nlohmann::json CpuCollector::makeEmptyResult() const
{
    return {
        {"user", 0.0},
        {"system", 0.0},
        {"nice", 0.0},
        {"idle", 0.0},
        {"iowait", 0.0},
        {"hi", 0.0},
        {"si", 0.0},
        {"steal", 0.0}
    };
}

nlohmann::json CpuCollector::calculatePercentages(const StCpuTimes& prev, const StCpuTimes& cur) const
{
    const std::uint64_t deltaTotal = cur.total() - prev.total();

    if (deltaTotal <= 0)
        return makeEmptyResult();

    return {
        {"user", calculatePercent(prev.user, cur.user, deltaTotal)},
        {"system", calculatePercent(prev.system, cur.system, deltaTotal)},
        {"nice", calculatePercent(prev.nice, cur.nice, deltaTotal)},
        {"idle", roundToOneDecimal(calculatePercent(prev.idle, cur.idle, deltaTotal))},
        {"iowait", calculatePercent(prev.iowait, cur.iowait, deltaTotal)},
        {"hi", calculatePercent(prev.hi, cur.hi, deltaTotal)},
        {"si", calculatePercent(prev.si, cur.si, deltaTotal)},
        {"steal", calculatePercent(prev.steal, cur.steal, deltaTotal)}
    };
}

double CpuCollector::calculatePercent(std::uint64_t prevVal, std::uint64_t curVal, std::uint64_t deltaTotal) const
{
    if (curVal < prevVal)
        return 0.0;

    return static_cast<double>(curVal - prevVal) * 100.0 / static_cast<double>(deltaTotal);
}