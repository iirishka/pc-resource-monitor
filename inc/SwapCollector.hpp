#ifndef _SWAP_COLLECTOR_HPP_
#define _SWAP_COLLECTOR_HPP_

#include "ICollector.hpp"

#include <cstdint>
#include <optional>
#include <string>

class SwapCollector : public ICollector
{
public:
    std::string name() const override;
    nlohmann::json collect() override;

private:
    struct StSwapInfo
    {
        std::uint64_t total{};
        std::uint64_t free{};
    };

    std::optional<StSwapInfo> readSwapInfo() const;
    double kibToMib(std::uint64_t value) const;
};

#endif