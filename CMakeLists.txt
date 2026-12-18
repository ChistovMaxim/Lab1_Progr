cmake_minimum_required(VERSION 3.16)
project(lab1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(lab1
    src/main.cpp
    src/Menu.cpp
    src/Color.cpp
    src/Image.cpp
    src/Canvas.cpp
    src/Shapes.cpp
    src/FloodFill.cpp
    src/TruchetTiles.cpp
    src/Exporter.cpp
)

target_include_directories(lab1 PRIVATE include)

if(MSVC)
    target_compile_options(lab1 PRIVATE /W4 /WX /utf-8)
else()
    target_compile_options(lab1 PRIVATE -Wall -Wextra -Werror -pedantic)
endif()
