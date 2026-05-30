cmake_minimum_required(VERSION 3.16)
project(qt3dcube VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets OpenGL OpenGLWidgets)

add_executable(qt3dcube
    main.cpp
    glwidget.cpp
    glwidget.h
)

target_link_libraries(qt3dcube PRIVATE
    Qt6::Widgets
    Qt6::OpenGL
    Qt6::OpenGLWidgets
    opengl32
)
