#ifndef _ICOLLECTOR_HPP_
#define _ICOLLECTOR_HPP_

#include <nlohmann/json.hpp>

#include <string>

class ICollector
{
public:
    virtual ~ICollector() = default;

    virtual std::string name() const = 0;
    virtual nlohmann::json collect() = 0;
};

#endif