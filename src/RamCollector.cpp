#include "RamCollector.hpp"
#include "ProcUtils.hpp"

#include <fstream>

std::string RamCollector::name() const { return "ram"; }

nlohmann::json RamCollector::collect()
{
    const std::optional<StRamInfo> ramInfo = readRamInfo();

    if (!ramInfo.has_value())
    {
        return {
            {"total", 0.0},
            {"free", 0.0},
            {"used", 0.0},
            {"buffCache", 0.0},
            {"available", 0.0}
        };
    }

    const StRamInfo& ram = ramInfo.value();

    std::uint64_t buffCache = ram.buffers + ram.cached + ram.sReclaimable;

    buffCache = subtractOrZero(buffCache, ram.shmem);

    std::uint64_t used = subtractOrZero(ram.total, ram.free);

    used = subtractOrZero(used, buffCache);
    
    return {
        {"total", roundToOneDecimal(kibToMib(ram.total))},
        {"free", kibToMib(ram.free)},
        {"used", kibToMib(used)},
        {"buffCache", kibToMib(buffCache)},
        {"available", kibToMib(ram.available)}
    };
}

std::optional<RamCollector::StRamInfo> RamCollector::readRamInfo() const
{
    std::ifstream file("/proc/meminfo");

    if (!file.is_open())
        return std::nullopt;

    StRamInfo ram;
    std::string title;
    std::uint64_t value = 0;
    std::string unit;

    while (file >> title >> value >> unit)
    {
        if (title == "MemTotal:")
            ram.total = value;
        else if (title == "MemFree:")
            ram.free = value;
        else if (title == "MemAvailable:")
            ram.available = value;
        else if (title == "Buffers:")
            ram.buffers = value;
        else if (title == "Cached:")
            ram.cached = value;
        else if (title == "SReclaimable:")
            ram.sReclaimable = value;
        else if (title == "Shmem:")
            ram.shmem = value;
    }

    if (ram.total == 0)
        return std::nullopt;

    return ram;
}
