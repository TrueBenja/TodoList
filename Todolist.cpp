#include "Todolist.hpp"

void TodoList::AddItem(std::string_view item)
{
    m_Items.emplace_back(item);
}

std::vector<std::string> &TodoList::GetItems()
{
    return m_Items;
}
