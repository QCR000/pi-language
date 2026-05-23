#include <vm/vm.h>
using namespace pi::vm;

void VM::run_in_operation()
{
    auto right = pop();
    auto left = pop();
    switch (right->type())
    {
        case Object::OBJECT_STRING:
        {
            run_in_string_operation(left, right);
            break;
        }
        case Object::OBJECT_LIST:
        {
            run_in_list_operation(left, right);
            break;
        }
        case Object::OBJECT_HASH:
        {
            run_in_hash_operation(left, right);
            break;
        }
        default:
            break;
    }
}

void VM::run_in_string_operation(const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right)
{
    if (left->type() != Object::OBJECT_STRING)
    {
        push_bool(false);
        return;
    }
    auto l = std::dynamic_pointer_cast<object::String>(left);
    auto r = std::dynamic_pointer_cast<object::String>(right);
    auto pos = r->m_value.find(l->m_value);
    if (pos != std::string::npos)
    {
        push_bool(true);
    }
    else
    {
        push_bool(false);
    }
}

void VM::run_in_list_operation(const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right)
{
    auto r = std::dynamic_pointer_cast<object::List>(right);
    for (auto & elem : r->m_elements)
    {
        if (left->type() == elem->type() && left->str() == elem->str())
        {
            push_bool(true);
            return;
        }
    }
    push_bool(false);
}

void VM::run_in_hash_operation(const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right)
{
    auto l = std::dynamic_pointer_cast<object::Hashable>(left);
    auto r = std::dynamic_pointer_cast<object::Hash>(right);
    if (!l)
    {
        push_bool(false);
        return;
    }
    auto it = r->m_pairs.find(l->hash());
    if (it == r->m_pairs.end())
    {
        push_bool(false);
    }
    else
    {
        push_bool(true);
    }
}