#include "ProcUtils.hpp"

#include <cctype>
#include <fstream>
#include <limits>
#include <sstream>
#include <cmath>


bool isProcessDirectory(const std::string& name)
{
    if (name.empty())
        return false;

    for (const char symbol : name)
    {
        if (!std::isdigit(static_cast<unsigned char>(symbol)))
            return false;
    }

    return true;
}

// защита от underflow
std::uint64_t subtractOrZero(std::uint64_t left, std::uint64_t right)
{
    if (left >= right)
        return left - right;

    return 0;
}

double kibToMib(std::uint64_t value)
{
    return static_cast<double>(value) / 1024.0;
}

std::uint64_t pagesToKiB(std::uint64_t pages, long pageSize)
{
    if (pageSize <= 0)
        return 0;

    return pages * static_cast<std::uint64_t>(pageSize) / 1024;
}

double roundToOneDecimal(double value)
{
    return std::round(value * 10.0) / 10.0;
}