cmake_minimum_required(VERSION 3.10)
project(draw C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

find_package(raylib REQUIRED)   # use system raylib

add_executable(draw source/main.cpp)
target_link_libraries(draw PRIVATE raylib dl m pthread)
