#include "SnapshotCollector.hpp"

void SnapshotCollector::addCollector(std::unique_ptr<ICollector> collector)
{
    collectors_.push_back(std::move(collector));
}

nlohmann::json SnapshotCollector::collect()
{
    std::lock_guard<std::mutex> lock(mutex_);

    nlohmann::json snapshot;

    for (const auto& collector : collectors_)
        snapshot[collector->name()] = collector->collect();

    return snapshot;
}