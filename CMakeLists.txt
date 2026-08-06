cmake_minimum_required(VERSION 3.20)

project(snake LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(snake src/main.cpp)

target_include_directories(snake PRIVATE include)

install(TARGETS snake DESTINATION bin)
