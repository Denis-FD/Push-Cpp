# Создаём библиотеку database
add_library(database
    push_storage.cpp
)

target_include_directories(database
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

# Ищем SQLite3
find_package(SQLite3 REQUIRED)

target_link_libraries(database
    PUBLIC
        SQLite::SQLite3
)

# -----------------------------
# Тестовый исполняемый файл
# -----------------------------
add_executable(database_test
    test.cpp
)

target_link_libraries(database_test
    PRIVATE
        database
        SQLite::SQLite3
)

# -----------------------------
# Регистрируем тест для CTest
# -----------------------------
add_test(NAME database_test COMMAND database_test)


