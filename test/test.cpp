#include <gtest/gtest.h>
#include "TodoList.hpp"
#include "JsonParse.hpp"

TEST(JsonToListTest, CorrectParsing)
{
    TodoList todoList{};
    todoList.AddItem("Call doctor.");
    todoList.AddItem("Pay rent.");
    todoList.AddItem("Change tyres.");
    todoList.AddItem("Call dad.");

    auto json = ParseJson("../../testlist.json");
    if (json)
    {
        ASSERT_TRUE(todoList == json.value());
    }
    else
    {
        ASSERT_TRUE(false);
    }
}
