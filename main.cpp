#include <print>
#include "Todolist.hpp"

int main()
{
    TodoList todoList{};
    todoList.AddItem("Get milk");
    todoList.AddItem("Get bread");
    std::println("{}", todoList);
}
