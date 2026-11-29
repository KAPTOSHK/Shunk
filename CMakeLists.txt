cmake_minimum_required(VERSION 3.16)
project(Example LANGUAGES CXX)

# Стандарт C++ (подойдет C++17 или C++20)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Указываем исполняемый файл и исходники
add_executable(Example
    main.cpp
    Shunk.cpp
    Shunk.hpp
)

# Поиск системного OpenGL (opengl32.lib на Windows)
find_package(OpenGL REQUIRED)

# Подключение библиотек: OpenGL + стандартные библиотеки WinAPI (gdi32, user32)
target_link_libraries(Example PRIVATE
    OpenGL::GL
    gdi32
    user32
)

# Опционально: раскомментируйте строку ниже, если хотите запускать окно без консоли в фоне
# set_target_properties(ShunkApp PROPERTIES WIN32_EXECUTABLE TRUE)