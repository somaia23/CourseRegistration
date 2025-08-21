cmake_minimum_required(VERSION 3.28)
project(DS)

set(CMAKE_CXX_STANDARD 23)

add_executable(DS main.cpp
        Course.cpp
        Course.h
        Admin.cpp
        Admin.h
        Validation.cpp
        Validation.h
        student.cpp
        Colors.cpp
        CourseCSVManager.cpp
        csvhandler.cpp
        GradeCSVManager.cpp)
