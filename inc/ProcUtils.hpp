#ifndef _PROC_UTILS_HPP_
#define _PROC_UTILS_HPP_

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>

bool isProcessDirectory(const std::string& name);

std::uint64_t subtractOrZero(std::uint64_t left, std::uint64_t right);

double kibToMib(std::uint64_t value);

std::uint64_t pagesToKiB(std::uint64_t pages, long pageSize);
double roundToOneDecimal(double value);

#endif