add_library(todolistlib STATIC TodoList.cpp JsonParse.cpp)
add_executable(todolist main.cpp)
target_link_libraries(todolist PRIVATE todolistlib)

