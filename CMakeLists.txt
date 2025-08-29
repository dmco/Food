message(STATUS "CMake version: ${CMAKE_VERSION}")
cmake_minimum_required(VERSION 3.14)
project(MyQtApp LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Set this to your actual Qt6 installation path
set(CMAKE_PREFIX_PATH "C:/Users/Brody/Documents/Qt/6.9.1/mingw_64/lib/cmake")
set(Qt6_DIR "C:/Users/Brody/Documents/Qt/6.9.1/mingw_64/lib/cmake/Qt6")

find_package(Qt6 COMPONENTS Widgets Sql REQUIRED)

add_executable(MyQtApp
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    database.cpp
    database.h
)

target_link_libraries(MyQtApp
    Qt6::Widgets
    Qt6::Sql
)