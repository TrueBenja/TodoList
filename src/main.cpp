#include <print>
#include "TodoList.hpp"
#include "JsonParse.hpp"

int main()
{
    std::expected<TodoList, std::string> todoList = ParseJson("./todolist.json");

    if (todoList)
    {
        std::println("{}", todoList.value());
    }
    else
    {
        std::println("{}", todoList.error());
    }
}
