# Push-Cpp --- C++ Push Broadcast Server

## Описание проекта

**Push-Cpp** --- это сервис пуш-рассылки в стиле SPSC (Server →
Clients), реализованный на C++ с использованием Boost.Asio, SQLite и Qt.

Проект предназначен для отправки и приёма push сообщений. В проекте есть реализация : 
- клиент-серверной архитектуры
- сериализации данных
- работы с базой данных
- многопоточности
- архитектуры масштабируемого push-сервиса

------------------------------------------------------------------------

## Архитектура проекта

```text
    Push-Cpp
    │
    ├── server/                # Push сервер
    ├── client_console/        # Консольный клиент
    ├── client_gui/            # GUI клиент (Qt 6)
    ├── client_lib/            # Общая клиентская библиотека
    ├── push_generator/        # Генератор push-сообщений
    ├── database/              # SQLite слой хранения
    ├── common/                # Общие утилиты, сериализация, протокол
    ├── network/               # Сетевые протоколы и transport слой
    ├── tests/                 # Unit и интеграционные тесты
    ├── CMakeLists.txt
    ├── conanfile.txt
    └── README.md
```

------------------------------------------------------------------------

## Основной функционал

### Push Server

-   Асинхронный TCP сервер (Boost.Asio)
-   Регистрация клиентов
-   Отправка push-сообщений всем подписчикам
-   Административный push-канал
-   Хранение событий в SQLite
-   Поддержка JSON / Binary сериализации
-   Graceful shutdown

### Клиенты

#### Console Client

-   Подключение к серверу
-   Получение push-уведомлений
-   Логирование событий

#### GUI Client (Qt 6)

-   Подписка на push-уведомления
-   UI отображение сообщений
-   История push-событий

### Push Generator

-   Симуляция push-событий
-   Admin режим (ручной ввод push)
-   Автогенерация событий

### Database Module

-   SQLite3 storage
-   Таблицы ServerEvents
-   CRUD API
-   Тестируемый слой БД

### Tests

-   GoogleTest\
-   Unit тесты сериализации\
-   Тесты БД\
-   Интеграционные тесты клиента и сервера

------------------------------------------------------------------------

## Технологии

```text
  Технология   Назначение
  ------------ --------------------
  C++20        Основной язык
  Boost.Asio   Асинхронная сеть
  SQLite3      Хранение событий
  Qt 6         GUI клиент
  GoogleTest   Unit-тесты
  Conan        Dependency manager
  CMake        Сборка проекта
```
------------------------------------------------------------------------

## Зависимости

### Обязательные

-   CMake ≥ 3.22
-   C++20 compiler (MSVC / GCC / Clang)
-   Conan 1.x или 2.x
-   Boost
-   SQLite3

### Опциональные

-   Qt 6 (для GUI клиента)
-   GoogleTest (для тестов)

------------------------------------------------------------------------

## Опции сборки

Проект использует следующие CMake-опции:

| Опция | Описание | По умолчанию |
|-----|--------|-------------|
| `BUILD_GUI` | Собирать Qt GUI клиент | `OFF` |
| `BUILD_TESTS` | Собирать unit-тесты (GoogleTest) | `ON` |
| `BUILD_QT_TESTS` | Собирать Qt GUI тесты | `OFF` |
| `BUILD_DNETWORK_BUILD_EXAMPLES` | Собрать Demo network | `OFF` |
| `BUILD_DSERVER_BUILD_EXAMPLES` | Собрать Demo server | `OFF` |

### Автоматическая логика
Если включены `BUILD_GUI=ON` **и** `BUILD_TESTS=ON`, то: BUILD_QT_TESTS автоматически включается

------------------------------------------------------------------------

## Сборка проекта

### 1 Установка Conan 2 (один раз)
Установить Conan 2 c сайта:

```text
https://conan.io/downloads
```

Определение профиля Conan:

```bash
conan profile detect --force
```

Узнать настройки для профиля default в Conan 2:

```bash
conan profile show -pr default
```

Если стоит в настройке compiler.cppstd=14 (тут стоит 14 стандарт CPP),
то нужно изменить на 20 стандарт CPP, читай далее.

Узнать путь к профилю : 

```bash
conan profile path default
```

Открой файл из пути и добавь / измени: 

```text
[settings]
compiler.cppstd=14 на compiler.cppstd=20
```

### 2 Установка зависимостей и генерация toolchain
Собираться будет долго (примерно 40 минут) т.к. скачиваются библиотеки (для скачки пакета Qt нужен VPN)

```bash
conan install . \
  --output-folder=build \
  --build=missing \
  -pr default
```

### 3  Конфигурация CMake. Для полной сборки необходимо включить все флаги сборки(см. далее):

В поле DCMAKE_TOOLCHAIN_FILE= (см. далее) нужно указать путь до conan_toolchain.cmake

```bash
cmake -S . -B build
-DCMAKE_TOOLCHAIN_FILE=build/build/generators/conan_toolchain.cmake
-DBUILD_GUI=ON
-DBUILD_TESTS=ON
-DNETWORK_BUILD_EXAMPLES=ON
-DSERVER_BUILD_EXAMPLES=ON
-DCMAKE_BUILD_TYPE=Release
```

### 4 Сборка проекта

```bash
cmake --build build --config Release
```

### 5 Запуск тестов

После сборки выполните:

```bash
cd build
ctest --output-on-failure
```

------------------------------------------------------------------------


## Запуск

### Запуск сервера

``` bash
./push_server
```

### Запуск push генератора

``` bash
./push_generator
```

### Запуск консольного клиента

``` bash
./client_console
```

### Запуск GUI клиента

``` bash
./client_gui
```

------------------------------------------------------------------------

## База данных

Используется SQLite файл:

```text
    push_storage.db
```

------------------------------------------------------------------------


## Архитектура взаимодействия

```text
    Push Generator → Server → Clients (GUI / Console)
                             ↓
                         SQLite Storage
```

------------------------------------------------------------------------


