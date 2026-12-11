cmake_minimum_required(VERSION 3.20)
project(STA_CC LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(stacc_cli src/main.cpp
        src/timing_engine.cpp)

target_include_directories(stacc_cli PRIVATE include)