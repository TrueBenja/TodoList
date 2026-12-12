#ifndef TODOLIST_HPP
#define TODOLIST_HPP

#include <format>
#include <vector>

class TodoList
{
public:
    TodoList()
    {
        m_Items.reserve(10);
    }

    ~TodoList()
    {
    }

    void AddItem(std::string_view item);

    std::vector<std::string> &GetItems();

private:
    std::vector<std::string> m_Items;
};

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

        for (const auto &item : todoList.GetItems())
        {
            if (todoList.GetItems().back() == item)
                std::format_to(std::back_inserter(temp), "{}", item);
            else
                std::format_to(std::back_inserter(temp), "{}\n", item);
        }

        return std::formatter<std::string_view>::format(temp, ctx);
    }
};

#endif // TODOLIST_HPP
