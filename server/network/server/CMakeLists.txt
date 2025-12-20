cmake_minimum_required(VERSION 3.16)
project(SCL-002 CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Boost REQUIRED COMPONENTS system)

add_subdirectory(src)
