#include "JsonParse.hpp"
#include <fstream>
#include <sstream>
#include <cstring>

std::expected<TodoList, std::string> ParseJson(std::filesystem::path path)
{
    std::ifstream input;
    input.open(path);

    if (!input.is_open())
    {
        return std::unexpected(std::string{"Unable to open file: "}.append(path));
    }

    std::stringstream sInput;
    sInput << input.rdbuf();

    char firstChar = sInput.get();

    if (sInput.failbit | sInput.eofbit)
    {
        return std::unexpected("Error parsing JSON");
    }

    constexpr auto max_size = std::numeric_limits<std::streamsize>::max();

    TodoList todoList{};
    if (firstChar == '{')
    {
        sInput.ignore(max_size, '"');

        char temp[20];
        sInput.get(temp, max_size, '"');

        if (sInput.failbit | sInput.eofbit)
        {
            return std::unexpected("Error parsing JSON value");
        }

        if (std::memcmp(temp, "todolist", strlen("todolist")))
        {
            sInput.ignore(max_size, '[');
        }
    }
}

std::expected<TodoItem, std::string> ParseItem(std::stringstream &input)
{
}
