cmake_minimum_required(VERSION 3.16)

project(push_server LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Boost REQUIRED COMPONENTS system)
find_package(SQLite3 REQUIRED)

include(CTest)
enable_testing()

# paths
#set(NETWORK_SERVER_DIR "${CMAKE_CURRENT_SOURCE_DIR}/network/server")
#set(NETWORK_CLIENT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/network/client")

set(SERVER_SRC_DIR  "${CMAKE_CURRENT_SOURCE_DIR}/server/src")
set(SERVER_TEST_DIR "${CMAKE_CURRENT_SOURCE_DIR}/server/tests")

#add_subdirectory(network/server)
#add_subdirectory(network/client)

# server
file(GLOB_RECURSE SERVER_SRC_FILES CONFIGURE_DEPENDS ${SERVER_SRC_DIR}/*.cpp)
add_executable(push_server ${SERVER_SRC_FILES})
target_include_directories(push_server PRIVATE "${SERVER_SRC_DIR}")
target_link_libraries(push_server PRIVATE SQLite::SQLite3)

# tests
if(BUILD_TESTING)
    find_package(GTest REQUIRED)

    file(GLOB_RECURSE SERVER_TEST_FILES CONFIGURE_DEPENDS ${SERVER_TEST_DIR}/*.cpp)
    add_executable(server_tests ${SERVER_TEST_FILES} ${SERVER_SRC_DIR}/server.cpp)
    target_include_directories(server_tests PRIVATE "${SERVER_SRC_DIR}")
    target_link_libraries(server_tests PRIVATE GTest::gtest GTest::gmock)

    add_test(NAME server_tests COMMAND server_tests)
endif()
