#ifndef _TASKS_COLLECTOR_HPP_
#define _TASKS_COLLECTOR_HPP_

#include "ICollector.hpp"

#include <optional>
#include <string>
#include <filesystem>

class TasksCollector : public ICollector
{
public:
    std::string name() const override;
    nlohmann::json collect() override;

private:
    std::optional<char> readProcessState(const std::filesystem::path& statePath) const;
};

#endif