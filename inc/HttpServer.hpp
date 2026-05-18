#ifndef _HTTP_SERVER_HPP_
#define _HTTP_SERVER_HPP_

#include "SnapshotCollector.hpp"

#include <httplib.h>
#include <string>

class HttpServer
{
public:
    HttpServer(SnapshotCollector& snapshotCollector, int port, std::string staticDirectory);
    bool run();

private:
    void configureRoutes();
    void configureStaticFiles();

    SnapshotCollector& snapshotCollector_;
    httplib::Server server_;

    int port_;
    std::string staticDirectory_;
};

#endif