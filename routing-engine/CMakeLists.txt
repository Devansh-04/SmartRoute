cmake_minimum_required(VERSION 3.20)

project(SmartRouteRoutingEngine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(smartroute
    src/main.cpp
    src/Graph.cpp
    src/Algorithms.cpp
)