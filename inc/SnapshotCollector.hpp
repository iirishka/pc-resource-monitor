#ifndef _SNAPSHOT_COLLECTOR_HPP_ 
#define _SNAPSHOT_COLLECTOR_HPP_
#include "ICollector.hpp"

#include <memory>
#include <mutex>
#include <nlohmann/json.hpp>
#include <vector>

class SnapshotCollector
{
public:
    void addCollector(std::unique_ptr<ICollector> collector);
    nlohmann::json collect();

private:
    std::vector<std::unique_ptr<ICollector>> collectors_;
    std::mutex mutex_;
};

#endif