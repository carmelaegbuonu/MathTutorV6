cmake_minimum_required(VERSION 4.3)
project(MathTutorV6)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(MathTutorV6
        main.cpp
        math_tutor.cpp
        math_tutor.h)
