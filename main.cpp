#include <print>
#include "Todolist.hpp"
#include "JsonParse.hpp"

#include <fstream>
#include <sstream>

int main()
{

    TodoList todoList{};
    todoList.AddItem("Get milk");
    todoList.AddItem("Get bread");
    std::println("{}", todoList);

    uint32_t id = 0;
    auto removed = todoList.RemoveItem(id);

    if (removed)
    {
        std::println("Removed '{}' from TODO list!", removed.value());
    }
    else
    {
        std::println("Couldn't find task with id '{}' in TODO list.", id);
    }

    std::println("{}", todoList);

    auto todoList2 = ParseJson("./todolist.json");

    if (todoList2)
    {
        TodoList gotit = todoList2.value();
        std::println("{}", todoList2.value());
    }
    else
    {
        std::println("{}", todoList2.error());
    }

    std::ifstream input;
    input.open("./todolist.json");
    std::stringstream sInput;
    sInput << input.rdbuf();
    auto tokens = TokenizeJson(sInput);
    if (tokens)
    {
        for (const auto &token : tokens.value())
        {
            std::println("{}", token);
        }
    }
}
