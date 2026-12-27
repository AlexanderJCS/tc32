cmake_minimum_required(VERSION 3.31)
project(tc32)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(tc32
        src/main.cpp
        src/computer/Computer.cpp
        src/computer/CPU.cpp
        src/computer/Memory.cpp
        src/assembler/Program.cpp
        src/Opcode.h
        src/compiler/Token.h
        src/compiler/Lexer.cpp
        src/compiler/Lexer.h
)