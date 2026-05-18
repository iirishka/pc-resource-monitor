#include "SwapCollector.hpp"
#include "ProcUtils.hpp"

#include <fstream>
#include <sstream>

std::string SwapCollector::name() const { return "swap"; }

nlohmann::json SwapCollector::collect()
{
    const std::optional<StSwapInfo> swapInfo = readSwapInfo();

    if (!swapInfo.has_value())
        return {
            {"total", 0.0},
            {"free", 0.0},
            {"used", 0.0}
        };

    const StSwapInfo& swap = swapInfo.value();

    std::uint64_t used = subtractOrZero(swap.total, swap.free);

    
    return {
        {"total", kibToMib(swap.total)},
        {"free", kibToMib(swap.free)},
        {"used", kibToMib(used)}
    };
}


std::optional<SwapCollector::StSwapInfo> SwapCollector::readSwapInfo() const
{
    std::ifstream file("/proc/meminfo");

    if (!file.is_open())
        return std::nullopt;

    StSwapInfo swap;

    bool hasTotal = false;
    bool hasFree = false;

    std::string line;

    while (std::getline(file, line))
    {
        std::istringstream stream(line);

        std::string title;
        std::uint64_t value = 0;

        stream >> title >> value;

        if (title == "SwapTotal:")
        {
            swap.total = value;
            hasTotal = true;
        }
        else if (title == "SwapFree:")
        {
            swap.free = value;
            hasFree = true;
        }
    }

    if (!hasTotal || !hasFree)
        return std::nullopt;

    return swap;
}

double SwapCollector::kibToMib(std::uint64_t value) const
{
    return static_cast<double>(value) / 1024.0;
}