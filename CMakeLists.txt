cmake_minimum_required(VERSION 3.15...4.4)
project(todo_list LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_BUILD_TYPE Debug)

add_executable(TodoList main.cpp Todolist.cpp Todolist.hpp JsonParse.cpp JsonParse.hpp)
