add_library(client_lib
    TcpClient.cpp
)

target_include_directories(client_lib PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(client_lib PUBLIC
    Boost::system
)

add_executable(client main.cpp)
target_link_libraries(client PRIVATE client_lib
)
