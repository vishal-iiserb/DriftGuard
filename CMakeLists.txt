cmake_minimum_required(VERSION 3.16)
project(driftguard CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON) 
   find_package(nlohmann_json 3.2.0 REQUIRED)
add_executable(test_run
    core/diff.cpp
    core/test_run.cpp
)

target_include_directories(test_run PRIVATE core)
target_link_libraries(test_run PRIVATE nlohmann_json::nlohmann_json)