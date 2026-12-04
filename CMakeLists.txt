cmake_minimum_required(VERSION 4.1)
project(sailfish CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(nlohmann_json REQUIRED)

add_subdirectory(src)
