#ifndef _CPU_COLLECTOR_HPP_
#define _CPU_COLLECTOR_HPP_

#include "ICollector.hpp"

#include <cstdint>
#include <optional>
#include <string>

class CpuCollector : public ICollector
{
public:
    std::string name() const override;
    nlohmann::json collect() override;

private:
    struct StCpuTimes
    {
        std::uint64_t user{};
        std::uint64_t system{};
        std::uint64_t nice{};
        std::uint64_t idle{};
        std::uint64_t iowait{};
        std::uint64_t hi{};
        std::uint64_t si{};
        std::uint64_t steal{};

        std::uint64_t total() const;
    };

    std::optional<StCpuTimes> readStCpuTimes() const;
    nlohmann::json makeEmptyResult() const;
    nlohmann::json calculatePercentages(const StCpuTimes& prev, const StCpuTimes& cur) const;
    double calculatePercent(std::uint64_t prevVal, std::uint64_t curVal, std::uint64_t deltaTotal) const;

    std::optional<StCpuTimes> previousTimes_;
};

#endif