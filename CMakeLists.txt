cmake_minimum_required(VERSION 3.20)
project(cpp-jlox LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(cpp-ast-lox
    src/lox.cpp
    src/lox.h
    src/scanner.h
    src/tokentype.h
    src/token.h
)

target_include_directories(cpp-ast-lox PRIVATE include src)
