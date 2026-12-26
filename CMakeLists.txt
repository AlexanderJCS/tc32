cmake_minimum_required(VERSION 3.31)
project(tc32)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(tc32
        main.cpp
        Computer.cpp
        CPU.cpp
        Memory.cpp
        Program.cpp
)