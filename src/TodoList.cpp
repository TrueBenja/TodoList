#include "TodoList.hpp"

bool operator==(const TodoList &lhs, const TodoList &rhs)
{
    return lhs.Items() == rhs.Items();
}

bool operator==(const TodoItem &lhs, const TodoItem &rhs)
{
    return lhs.Id() == rhs.Id() && lhs.Task() == rhs.Task();
}

void TodoList::AddItem(std::string_view item)
{
    uint32_t id = 1;

    if (!m_Items.empty())
    {
        id = m_Items.back().Id() + 1;
    }

    m_Items.emplace_back(id, item);
}

void TodoList::AddItem(TodoItem item)
{
    m_Items.emplace_back(item);
}

std::list<TodoItem> TodoList::Items() const
{
    return m_Items;
}

std::expected<TodoItem, std::string> TodoList::RemoveItem(uint32_t id)
{
    TodoItem removed;
    bool found = false;

    for (const auto &item : m_Items)
    {
        if (item.Id() == id)
        {
            removed = item;
            m_Items.remove(item);
            found = true;
            break;
        }
    }

    if (found)
    {
        return removed;
    }
    else
    {
        return std::unexpected("Item with id '" + std::to_string(id) + "' not found");
    }
}
