#include "CpuCollector.hpp"
#include "GeneralInfoCollector.hpp"
#include "HttpServer.hpp"
#include "ProcessTableCollector.hpp"
#include "RamCollector.hpp"
#include "SnapshotCollector.hpp"
#include "SwapCollector.hpp"
#include "TasksCollector.hpp"

#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>

int main(int argc, char* argv[])
{
    int port = 8080;
    std::string staticDirectory = "./res/web";

    if (argc >= 2)
        try
        {
            port = std::stoi(argv[1]);
        }
        catch (...)
        {
            std::cerr << "Invalid port value\n";
            return EXIT_FAILURE;
        }

    if (argc >= 3)
        staticDirectory = argv[2];

    SnapshotCollector snapshotCollector;

    snapshotCollector.addCollector(std::make_unique<GeneralInfoCollector>());
    snapshotCollector.addCollector(std::make_unique<TasksCollector>());
    snapshotCollector.addCollector(std::make_unique<CpuCollector>());
    snapshotCollector.addCollector(std::make_unique<RamCollector>());
    snapshotCollector.addCollector(std::make_unique<SwapCollector>());
    snapshotCollector.addCollector(std::make_unique<ProcessTableCollector>());

    HttpServer server(snapshotCollector, port, staticDirectory);

    if (!server.run())
    {
        std::cerr << "Failed to start HTTP server on port " << port << "\n";

        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}