#ifndef _GENERAL_INFO_COLLECTOR_HPP_
#define _GENERAL_INFO_COLLECTOR_HPP_

#include <cstdint>
#include <string>

#include "ICollector.hpp"

class GeneralInfoCollector : public ICollector
{
public:
    std::string name() const override;
    nlohmann::json collect() override;

private:
    std::string formatUptime(std::uint64_t uptime) const;
    std::string readCurrentTime() const;
    std::string readUptime() const;
    int readUsersCount() const;
    nlohmann::json readLoadAverage() const;
};

#endif