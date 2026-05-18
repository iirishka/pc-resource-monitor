#include "HttpServer.hpp"

#include <filesystem>
#include <iostream>
#include <nlohmann/json.hpp>
#include <utility>

HttpServer::HttpServer(SnapshotCollector& snapshotCollector, int port, std::string staticDirectory):
snapshotCollector_(snapshotCollector), port_(port), staticDirectory_(std::move(staticDirectory))
{
    configureRoutes();
    configureStaticFiles();
}

bool HttpServer::run()
{
    std::cout << "PC monitor backend started\n";
    std::cout << "API: http://localhost:" << port_ << "/api/metrics\n";
    std::cout << "UI:  http://localhost:" << port_ << "/\n";

    return server_.listen("0.0.0.0", port_);
}


void HttpServer::configureRoutes()
{
    server_.Get("/api/metrics",
        [this](const httplib::Request&, httplib::Response& response)
        {
            try
            {
                const nlohmann::json snapshot = snapshotCollector_.collect();

                response.set_content(snapshot.dump(), "application/json");
            }
            catch (...)
            {
                response.status = 500;

                response.set_content(R"({"error":"failed to collect system snapshot"})",
                    "application/json");
            }
        }
    );
}

void HttpServer::configureStaticFiles()
{
    if (!std::filesystem::exists(staticDirectory_))
    {
        std::cerr << "Frontend directory not found: "<< staticDirectory_ << "\n";
        return;
    }

    const bool mounted = server_.set_mount_point("/", staticDirectory_);

    if (!mounted)
        std::cerr << "Failed to mount frontend directory: " << staticDirectory_ << "\n";
}