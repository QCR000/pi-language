#include <vm/vm.h>
using namespace pi::vm;

void VM::run_index_operation()
{
    auto index = pop();
    auto left = pop();
    switch (left->type())
    {
        case Object::OBJECT_LIST:
        {
            if (index->type() == Object::OBJECT_INTEGER)
            {
                run_list_index_operation(left, index);
            }
            break;
        }
        case Object::OBJECT_HASH:
        {
            if (index->type() == Object::OBJECT_STRING)
            {
                run_hash_index_operation(left, index);
            }
            break;
        }
        case Object::OBJECT_STRING:
        {
            if (index->type() == Object::OBJECT_INTEGER)
            {
                run_string_index_operation(left, index);
            }
            break;
        }
        default:
            break;
    }
}

void VM::run_list_index_operation(const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & index)
{
    auto l = std::dynamic_pointer_cast<object::List>(left);
    auto i = std::dynamic_pointer_cast<object::Integer>(index);
    auto idx = i->m_value;
    auto max = (int64_t)l->m_elements.size();
    if (idx < -max || idx >= max)
    {
        push_null();
        return;
    }
    if (idx < 0)
    {
        idx += max;
    }
    auto obj = l->m_elements[idx];
    push(obj);
}

void VM::run_hash_index_operation(const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & index)
{
    auto l = std::dynamic_pointer_cast<object::Hash>(left);
    auto hashable = std::dynamic_pointer_cast<object::Hashable>(index);
    if (!hashable)
    {
        push_error("hash index not support hashable: %s", index->name().c_str());
        return;
    }
    auto it = l->m_pairs.find(hashable->hash());
    if (it == l->m_pairs.end())
    {
        push_null();
        return;
    }
    push(it->second.m_value);
}

void VM::run_string_index_operation(const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & index)
{
    auto l = std::dynamic_pointer_cast<object::String>(left);
    auto i = std::dynamic_pointer_cast<object::Integer>(index);
    auto idx = i->m_value;
    auto max = (int64_t)l->m_value.size();
    if (idx < -max || idx >= max)
    {
        push_null();
        return;
    }
    if (idx < 0)
    {
        idx += max;
    }
    string val;
    val = l->m_value[idx];
    push_string(val);
}

void VM::run_index_assign_operation()
{
    auto index = pop();
    auto left = pop();
    auto value = pop();
    switch (left->type())
    {
        case Object::OBJECT_LIST:
        {
            if (index->type() == Object::OBJECT_INTEGER)
            {
                run_list_index_assign_operation(left, index, value);
            }
            break;
        }
        case Object::OBJECT_HASH:
        {
            if (index->type() == Object::OBJECT_STRING)
            {
                run_hash_index_assign_operation(left, index, value);
            }
            break;
        }
        default:
            break;
    }
}

void VM::run_list_index_assign_operation(const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & index, const std::shared_ptr<Object> & value)
{
    auto l = std::dynamic_pointer_cast<object::List>(left);
    auto i = std::dynamic_pointer_cast<object::Integer>(index);
    auto idx = i->m_value;
    auto max = (int64_t)l->m_elements.size();
    if (idx < -max || idx >= max)
    {
        push_error("list index out of range: %s", l->name().c_str());
        return;
    }
    if (idx < 0)
    {
        idx += max;
    }
    l->m_elements[idx] = value;
}

void VM::run_hash_index_assign_operation(const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & index, const std::shared_ptr<Object> & value)
{
    auto l = std::dynamic_pointer_cast<object::Hash>(left);
    auto hashable = std::dynamic_pointer_cast<object::Hashable>(index);
    if (!hashable)
    {
        push_error("hash index not support hashable: %s", index->name().c_str());
        return;
    }
    HashPair pair;
    pair.m_key = index;
    pair.m_value = value;
    l->m_pairs[hashable->hash()] = pair;
}
