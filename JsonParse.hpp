#ifndef JSONPARSE_HPP
#define JSONPARSE_HPP

#include <filesystem>
#include <expected>
#include "Todolist.hpp"

std::expected<std::list<std::string>, std::string> TokenizeJson(std::stringstream &input);
std::expected<TodoList, std::string> ParseJson(std::filesystem::path path);
std::expected<TodoItem, std::string> ParseItem(std::stringstream &input);

#endif // JSONPARSE_HPP
