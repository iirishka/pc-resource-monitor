cmake_minimum_required(VERSION 3.16)

project(pc_monitor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(BACKEND_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/inc)
set(BACKEND_SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)

file(GLOB_RECURSE BACKEND_SOURCES CONFIGURE_DEPENDS
    ${BACKEND_SOURCE_DIR}/*.cpp
)

add_executable(pc_monitor
    ${BACKEND_SOURCES}
)

target_include_directories(pc_monitor PRIVATE
    ${BACKEND_INCLUDE_DIR}
)

find_package(Threads REQUIRED)
find_package(nlohmann_json REQUIRED)
find_package(PkgConfig REQUIRED)

pkg_search_module(CPP_HTTPLIB REQUIRED IMPORTED_TARGET cpp-httplib)

target_link_libraries(pc_monitor PRIVATE
    Threads::Threads
    nlohmann_json::nlohmann_json
    PkgConfig::CPP_HTTPLIB
)

target_compile_options(pc_monitor PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)