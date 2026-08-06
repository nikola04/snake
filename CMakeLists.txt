cmake_minimum_required(VERSION 3.20)

project(snake LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(snake src/main.cpp
                    src/Game.cpp
                    src/Renderer.cpp
                    src/Snake.cpp
                    src/Terminal.cpp
                    src/Input.cpp
                    src/Food.cpp)

target_include_directories(snake PRIVATE include)

install(TARGETS snake DESTINATION bin)
