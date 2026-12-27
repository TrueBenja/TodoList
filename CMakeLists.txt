cmake_minimum_required(VERSION 3.15...4.4)
project(todo_list LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_BUILD_TYPE Debug)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_subdirectory(src)
add_subdirectory(test)
target_include_directories(todolist PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_include_directories(todolistlib PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_include_directories(test PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
