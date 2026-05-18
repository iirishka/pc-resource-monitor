#ifndef _PROCESS_TABLE_COLLECTOR_HPP_
#define _PROCESS_TABLE_COLLECTOR_HPP_

#include "ICollector.hpp"

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <unordered_map>

class ProcessTableCollector : public ICollector
{
public:
    ProcessTableCollector();

    std::string name() const override;
    nlohmann::json collect() override;

private:
    struct StProcessStat
    {
        int pid{};
        std::string command;
        char state{};
        std::uint64_t cpuTimeTicks{};
        int priority{};
        int nice{};
        std::uint64_t virtualMemoryKiB{};
        std::uint64_t residentMemoryKiB{};
    };
    std::optional<nlohmann::json> collectProcess(const std::filesystem::path &processPath,
                                                 const std::optional<std::uint64_t> &totalCpuTime, const std::optional<std::uint64_t> &totalMemoryKiB,
                                                 std::unordered_map<int, std::uint64_t> &currentProcessTimes) const;

    void NewFunction(const std::filesystem::__cxx11::path &processPath, const std::optional<ProcessTableCollector::StProcessStat> &stat) const;

    std::optional<StProcessStat> readProcessStat(const std::filesystem::path& statPath) const;
    std::optional<std::uint64_t> readTotalCpuTime() const;
    std::optional<std::uint64_t> readTotalMemoryKiB() const;
    std::optional<std::uint64_t> readUid(const std::filesystem::path& statusPath) const;
    std::uint64_t readSharedMemoryKiB(const std::filesystem::path& statmPath) const;
    std::string readUserName(std::uint64_t uid) const;

    std::string formatProcessTime(std::uint64_t processTime) const;

    double calculateCpuPercent(int pid, std::uint64_t processTime, std::uint64_t totalCpuTime) const;
    double calculateMemoryPercent(std::uint64_t residentMemoryKiB, std::uint64_t totalMemoryKiB) const;

    std::unordered_map<int, std::uint64_t> previousProcessTimes_;
    std::optional<std::uint64_t> previousTotalCpuTime_;

    long clockTicks_;
    long pageSize_;
    long cpuCount_;
};

#endif