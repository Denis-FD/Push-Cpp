# ========================
# Server executable
# ========================
add_executable(PushServer
    src/main.cpp
    src/server.cpp
    src/dispatcher.cpp    
    src/server.h
    src/dispatcher.h
    src/common.h
)

target_include_directories(PushServer
    PRIVATE src
)

# ========================
# GoogleTest (FetchContent)
# ========================
include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

# ========================
# Tests executable
# ========================
 
add_executable(PushServerTests
    tests/test_suite.cpp
    tests/fake_client.h
    tests/test_dispatcher.h
    src/server.cpp
    src/dispatcher.cpp    
    src/server.h
    src/dispatcher.h
    src/common.h
)

target_include_directories(PushServerTests
    PRIVATE
        src
        tests
)

target_link_libraries(PushServerTests
    PRIVATE
        gtest_main
)

add_test(
    NAME PushServerTests
    COMMAND PushServerTests
)
