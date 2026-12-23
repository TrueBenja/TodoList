#include "JsonParse.hpp"
#include <fstream>
#include <sstream>
#include <ranges>

std::expected<std::list<std::string>, std::string> TokenizeJson(std::stringstream &input)
{
    std::list<std::string> tokens{};

    while (!input.eofbit)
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
        default:
            if (std::isdigit(static_cast<uint8_t>(c)))
            {
                std::string token{c};
                for (char ch : std::views::istream<char>(input) | std::views::take_while([](char ch) {
                                   return std::isdigit(static_cast<uint8_t>(ch));
                               }))
                {
                    token.push_back(ch);
                }
                tokens.emplace_back(token);
            }
            if (input.failbit)
            {
                return std::unexpected("Error in tokenizer");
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
    }
    else
    {
        return std::unexpected(tokens.error());
    }
}

std::expected<TodoItem, std::string> ParseItem(std::stringstream &input)
{
}
