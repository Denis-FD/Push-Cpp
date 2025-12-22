# Push-CPP
Проект на C++ с использованием Qt6 и Boost.

---

## Требуемое ПО

Перед сборкой необходимо установить:

1. [Qt 6.8.3](https://www.qt.io/download)  
2. [Conan 2](https://conan.io/downloads.html)  
3. [CMake 3.5 или выше](https://cmake.org/download/)

---

## Сборка через командную строку и Qt Creator

1. Откройте командную строку и перейдите в папку с проектом: cd путь\к\проекту
2. Установите зависимости Boost через Conan. В командой строке: conan install . --output-folder=build --build=missing
3. Откройте проект с помощью Qt Creator
4. Соберите проект в Qt Creator
5. Запустите проект в Qt Creator