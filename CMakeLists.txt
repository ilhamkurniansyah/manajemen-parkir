cmake_minimum_required(VERSION 3.21)

project(ParkirKampus
    VERSION 1.0.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(parkir
    src/main.cpp
    src/mainwindow.cpp
    src/mainwindow.h
    src/core.cpp
    src/core.h
    src/flaptable.cpp
    src/flaptable.h
    resources.qrc
)

target_link_libraries(parkir PRIVATE Qt6::Widgets)
target_compile_definitions(parkir PRIVATE DATA_PATH="${CMAKE_SOURCE_DIR}/data/parkir.csv")
