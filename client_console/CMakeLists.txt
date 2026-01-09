# ============================================================
# client_console/CMakeLists.txt
# ============================================================
# ------------------------------------------------------------
# Опции подпроекта
# ------------------------------------------------------------

# Использовать fake-клиент вместо реального client_lib
option(CLIENT_CONSOLE_USE_FAKE_CLIENT
       "Use fake push client instead of real client_lib"
       ON)

# ------------------------------------------------------------
# Исходные файлы client_console
# ------------------------------------------------------------

set(CLIENT_CONSOLE_SOURCES
    src/client_console.cpp
    src/client_console_ui.cpp
)

set(CLIENT_CONSOLE_HEADERS
    src/client_console_ui.h
    src/fake_push_client.h
)

# ------------------------------------------------------------
# Исполняемый файл
# ------------------------------------------------------------

add_executable(client_console
    ${CLIENT_CONSOLE_SOURCES}
    ${CLIENT_CONSOLE_HEADERS}
)

# ------------------------------------------------------------
# Include-директории
# ------------------------------------------------------------

target_include_directories(client_console
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)
# ------------------------------------------------------------
# Выбор fake / real клиента
# ------------------------------------------------------------

if (CLIENT_CONSOLE_USE_FAKE_CLIENT)
    message(STATUS "client_console: using FAKE push client")
    target_compile_definitions(client_console
        PRIVATE USE_FAKE_PUSH_CLIENT
    )
else()
    message(STATUS "client_console: using REAL client_lib")
    target_link_libraries(client_console
        PRIVATE client_lib
    )
endif()




