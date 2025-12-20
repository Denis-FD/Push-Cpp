cmake_minimum_required(VERSION 3.15)
project(TcpClient CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Boost REQUIRED COMPONENTS system)

add_subdirectory(src)
