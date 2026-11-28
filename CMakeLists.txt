cmake_minimum_required(VERSION 3.16)

project(Squash VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(squash
    src/main.cpp
    src/encoding.cpp
    src/varint.cpp
    src/compressor.cpp
    src/format.cpp
    src/parser.cpp
)

target_include_directories(squash PRIVATE include)