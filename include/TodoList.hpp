#ifndef TODOLIST_HPP
#define TODOLIST_HPP

#include <format>
#include <list>
#include <expected>

class TodoItem
{
public:
    TodoItem(uint32_t id, std::string_view task) : m_Task(task), m_Id(id)
    {
    }

    TodoItem()
    {
    }

    ~TodoItem()
    {
    }

    bool operator==(const TodoItem &other)
    {
        return this->m_Id == other.m_Id;
    }

    uint32_t Id() const
    {
        return m_Id;
    }

    std::string Task() const
    {
        return m_Task;
    }

    void SetId(uint32_t id)
    {
        m_Id = id;
    }

    void SetTask(std::string_view task)
    {
        m_Task = task;
    }

private:
    uint32_t m_Id;
    std::string m_Task;
};

class TodoList
{
public:
    TodoList()
    {
    }

    ~TodoList()
    {
    }

    void AddItem(std::string_view item);
    void AddItem(TodoItem item);
    std::expected<TodoItem, std::string> RemoveItem(uint32_t id);

    std::list<TodoItem> Items() const;

private:
    std::list<TodoItem> m_Items;
};

bool operator==(const TodoList &lhs, const TodoList &rhs);
bool operator==(const TodoItem &lhs, const TodoItem &rhs);

template <>
struct std::formatter<TodoList> : std::formatter<std::string_view>
{
    constexpr auto parse(std::format_parse_context &ctx)
    {
        return ctx.begin();
    }

    auto format(TodoList &todoList, std::format_context &ctx) const
    {
        std::string temp;

        for (const auto &item : todoList.Items())
        {
            if (todoList.Items().back() == item)
                std::format_to(std::back_inserter(temp), "{}. {}", item.Id(), item.Task());
            else
                std::format_to(std::back_inserter(temp), "{}. {}\n", item.Id(), item.Task());
        }

        return std::formatter<std::string_view>::format(temp, ctx);
    }
};

template <>
struct std::formatter<TodoItem> : std::formatter<std::string_view>
{
    constexpr auto parse(std::format_parse_context &ctx)
    {
        return ctx.begin();
    }

    auto format(TodoItem &todoItem, std::format_context &ctx) const
    {
        std::string temp;
        std::format_to(std::back_inserter(temp), "{}. {}", todoItem.Id(), todoItem.Task());

        return std::formatter<std::string_view>::format(temp, ctx);
    }
};

#endif // TODOLIST_HPP
