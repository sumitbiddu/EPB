

cmake_minimum_required(VERSION 3.16)

project(Qt_Assessment VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS
    Widgets
    Charts
)

qt_add_executable(Qt_Assessment
    main.cpp
    MainWindow.h
    MainWindow.cpp
)

target_link_libraries(Qt_Assessment PRIVATE
    Qt6::Widgets
    Qt6::Charts
)
