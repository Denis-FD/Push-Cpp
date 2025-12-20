add_library(network_lib
    TcpServer.cpp
    TcpSession.cpp
)

target_include_directories(network_lib PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(network_lib PUBLIC
    Boost::system
)

add_executable(server main.cpp)
target_link_libraries(server PRIVATE network_lib)
