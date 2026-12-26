#include "JsonParse.hpp"
#include <fstream>
#include <sstream>

std::expected<std::list<std::string>, std::string> TokenizeJson(std::stringstream &input)
{
    std::list<std::string> tokens{};

    while (!input.eof())
    {
        char c = input.get();

        switch (c)
        {
        case ' ':
        case '\n':
            continue;
        case '{':
            tokens.emplace_back("{");
            break;
        case '}':
            tokens.emplace_back("}");
            break;
        case '[':
            tokens.emplace_back("[");
            break;
        case ']':
            tokens.emplace_back("]");
            break;
        case ',':
            tokens.emplace_back(",");
            break;
        case '"':
            tokens.emplace_back("\"");
            break;
        case ':':
            tokens.emplace_back(":");
            break;
        default:
            if (std::isdigit(static_cast<uint8_t>(c)))
            {
                std::string token{c};

                while (input.peek() != ',')
                {
                    uint8_t ch = input.get();
                    if (std::isdigit(ch))
                    {
                        token.push_back(ch);
                    }
                }

                tokens.emplace_back(token);
            }
            else if (std::isalnum(static_cast<uint8_t>(c)))
            {
                std::string token{c};

                while (input.peek() != '"')
                {
                    uint8_t ch = input.get();
                    if (std::isalnum(ch) || ch == ' ')
                    {
                        token.push_back(ch);
                    }
                }

                tokens.emplace_back(token);
            }
            else
            {
                input.ignore(1);
                // return std::unexpected("Error in tokenizer");
            }
            break;
        }
    }

    return tokens;
}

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

    auto tokens = TokenizeJson(sInput);

    if (tokens)
    {
        TodoList todoList{};
        std::string error;

        if (tokens.value().front() == "{")
        {
            ParseObject(tokens.value(), &todoList, &error);
        }
        else
        {
            return std::unexpected("Error: Missing curly brace.");
        }

        if (!error.empty())
        {
            return std::unexpected(error);
        }

        return todoList;
    }
    else
    {
        return std::unexpected(tokens.error());
    }
}

void ParseItem(std::list<std::string> &tokens, TodoList *todoList, std::string *error)
{
    // If comma, remove it
    if (tokens.front() == ",")
    {
        tokens.pop_front();
    }

    // Pops starting curly brace
    tokens.pop_front();

    if (tokens.front() == "\"")
    {
        // Pops quote
        tokens.pop_front();

        TodoItem item{};

        if (tokens.front() == "id")
        {
            tokens.pop_front(); // id
            tokens.pop_front(); // quote
            tokens.pop_front(); // colon
            item.SetId(std::stoi(tokens.front()));
            tokens.pop_front(); // number
            tokens.pop_front(); // comma
            tokens.pop_front(); // quote

            if (tokens.front() == "task")
            {
                tokens.pop_front(); // task
                tokens.pop_front(); // quote
                tokens.pop_front(); // colon
                tokens.pop_front(); // quote
                item.SetTask(tokens.front());
                tokens.pop_front(); // task text
                tokens.pop_front(); // quote

                todoList->AddItem(item);
            }
            else
            {
                error->append("Error: Missing task.\n");
            }
        }
        else
        {
            error->append("Error: Missing id.\n");
        }
    }
    else
    {
        error->append("Error: Missing key in todolist item.\n");
    }

    // Pops ending curly brace
    tokens.pop_front();
}

void ParseObject(std::list<std::string> &tokens, TodoList *todoList, std::string *error)
{
    // Pops starting curly brace
    tokens.pop_front();

    if (tokens.front() == "\"")
    {
        // Pops quote
        tokens.pop_front();
        std::string name = tokens.front();
        // Pops name
        tokens.pop_front();
        // Pops quote
        tokens.pop_front();

        if (name == "todolist")
        {
            // Pops colon
            tokens.pop_front();
            ParseList(tokens, todoList, error);
        }
        else
        {
            error->append("Error: Unknown key.\n");
        }
    }
    else
    {
        error->append("Error: Missing quote.\n");
    }

    // Pops ending curly brace
    tokens.pop_front();
}

void ParseList(std::list<std::string> &tokens, TodoList *todoList, std::string *error)
{
    if (tokens.front() == "[")
    {
        // Pops starting square bracket
        tokens.pop_front();

        do
        {
            ParseItem(tokens, todoList, error);

        } while (tokens.front() == ",");

        // Pops ending square bracket
        tokens.pop_front();
    }
    else
    {
        error->append("Error: Not a list.\n");
    }
}
