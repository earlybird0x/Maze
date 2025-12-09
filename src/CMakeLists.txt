cmake_minimum_required(VERSION 3.16)
project(MazeApp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    model/*.cc
    controller/*.cc
    view/*.cc
    model/*.h
    controller/*.h
    view/*.h
    model/*.ui
    controller/*.ui
    view/*.ui
)

qt_add_executable(MazeApp
    ${SOURCES}
)

target_link_libraries(MazeApp PRIVATE Qt6::Widgets)
