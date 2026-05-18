#ifndef _RAM_COLLECTOR_HPP_
#define _RAM_COLLECTOR_HPP_

#include "ICollector.hpp"

#include <cstdint>
#include <optional>
#include <string>

class RamCollector : public ICollector
{
public:
    std::string name() const override;
    nlohmann::json collect() override;

private:
    struct StRamInfo
    {
        std::uint64_t total{};
        std::uint64_t free{};
        std::uint64_t available{};
        std::uint64_t buffers{};
        std::uint64_t cached{};
        std::uint64_t sReclaimable{};
        std::uint64_t shmem{};
    };

    std::optional<StRamInfo> readRamInfo() const;
};

#endif