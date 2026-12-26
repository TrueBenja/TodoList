#ifndef JSONPARSE_HPP
#define JSONPARSE_HPP

#include <filesystem>
#include <expected>
#include "Todolist.hpp"

std::expected<std::list<std::string>, std::string> TokenizeJson(std::stringstream &input);
std::expected<TodoList, std::string> ParseJson(std::filesystem::path path);

void ParseItem(std::list<std::string> &tokens, TodoList *todoList, std::string *error);
void ParseObject(std::list<std::string> &tokens, TodoList *todoList, std::string *error);
void ParseList(std::list<std::string> &tokens, TodoList *todoList, std::string *error);

#endif // JSONPARSE_HPP
