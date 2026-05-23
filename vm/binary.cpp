#include <vm/vm.h>
using namespace pi::vm;

void VM::run_binary_operation(Code::Opcode op)
{
    std::shared_ptr<Object> right = pop();
    std::shared_ptr<Object> left = pop();
    switch (left->type())
    {
        case Object::OBJECT_INTEGER:
        {
            if (right->type() == Object::OBJECT_INTEGER)
            {
                run_binary_integer_operation(op, left, right);
            }
            else if (right->type() == Object::OBJECT_FLOAT)
            {
                run_binary_float_operation(op, cast_from_integer_to_float(left), right);
            }
            else if (right->type() == Object::OBJECT_STRING)
            {
                run_binary_string_integer_operation(op, right, left);
            }
            else if (right->type() == Object::OBJECT_LIST)
            {
                run_binary_list_integer_operation(op, right, left);
            }
            break;
        }
        case Object::OBJECT_FLOAT:
        {
            if (right->type() == Object::OBJECT_INTEGER)
            {
                run_binary_float_operation(op, left, cast_from_integer_to_float(right));
            }
            else if (right->type() == Object::OBJECT_FLOAT)
            {
                run_binary_float_operation(op, left, right);
            }
            break;
        }
        case Object::OBJECT_STRING:
        {
            if (right->type() == Object::OBJECT_STRING)
            {
                run_binary_string_operation(op, left, right);
            }
            else if (right->type() == Object::OBJECT_INTEGER)
            {
                run_binary_string_integer_operation(op, left, right);
            }
            break;
        }
        case Object::OBJECT_LIST:
        {
            if (right->type() == Object::OBJECT_LIST)
            {
                run_binary_list_operation(op, left, right);
            }
            else if (right->type() == Object::OBJECT_INTEGER)
            {
                run_binary_list_integer_operation(op, left, right);
            }
            break;
        }
        default:
            break;
    }
}

void VM::run_binary_integer_operation(Code::Opcode op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right)
{
    auto l = std::dynamic_pointer_cast<object::Integer>(left);
    auto r = std::dynamic_pointer_cast<object::Integer>(right);
    switch (op)
    {
        case Code::OP_ADD:
        {
            push_integer(l->m_value + r->m_value);
            break;
        }
        case Code::OP_SUB:
        {
            push_integer(l->m_value - r->m_value);
            break;
        }
        case Code::OP_MUL:
        {
            push_integer(l->m_value * r->m_value);
            break;
        }
        case Code::OP_DIV:
        {
            push_integer(l->m_value / r->m_value);
            break;
        }
        case Code::OP_MOD:
        {
            push_integer(l->m_value % r->m_value);
            break;
        }
        default:
            break;
    }
}

void VM::run_binary_float_operation(Code::Opcode op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right)
{
    auto l = std::dynamic_pointer_cast<object::Float>(left);
    auto r = std::dynamic_pointer_cast<object::Float>(right);
    switch (op)
    {
        case Code::OP_ADD:
        {
            push_float(l->m_value + r->m_value);
            break;
        }
        case Code::OP_SUB:
        {
            push_float(l->m_value - r->m_value);
            break;
        }
        case Code::OP_MUL:
        {
            push_float(l->m_value * r->m_value);
            break;
        }
        case Code::OP_DIV:
        {
            push_float(l->m_value / r->m_value);
            break;
        }
        default:
            break;
    }
}

void VM::run_binary_string_operation(Code::Opcode op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right)
{
    auto l = std::dynamic_pointer_cast<object::String>(left);
    auto r = std::dynamic_pointer_cast<object::String>(right);
    switch (op)
    {
        case Code::OP_ADD:
        {
            push_string(l->m_value + r->m_value);
            break;
        }
        default:
            break;
    }
}

void VM::run_binary_string_integer_operation(Code::Opcode op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right)
{
    auto l = std::dynamic_pointer_cast<object::String>(left);
    auto r = std::dynamic_pointer_cast<object::Integer>(right);
    switch (op)
    {
        case Code::OP_MUL:
        {
            string s;
            auto repeat = r->m_value;
            for (int i = 0; i < repeat; i++)
            {
                s += l->m_value;
            }
            push_string(s);
            break;
        }
        default:
            break;
    }
}

void VM::run_binary_list_operation(Code::Opcode op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right)
{
    auto l = std::dynamic_pointer_cast<object::List>(left);
    auto r = std::dynamic_pointer_cast<object::List>(right);
    switch (op)
    {
        case Code::OP_ADD:
        {
            std::shared_ptr<object::List> list(new object::List());
            for (auto & elem : l->m_elements)
            {
                list->m_elements.push_back(elem);
            }
            for (auto & elem : r->m_elements)
            {
                list->m_elements.push_back(elem);
            }
            push(list);
            break;
        }
        default:
            break;
    }
}

void VM::run_binary_list_integer_operation(Code::Opcode op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right)
{
    auto l = std::dynamic_pointer_cast<object::List>(left);
    auto r = std::dynamic_pointer_cast<object::Integer>(right);
    switch (op)
    {
        case Code::OP_MUL:
        {
            std::shared_ptr<object::List> list(new object::List());
            for (int i = 0; i < r->m_value; i++)
            {
                for (auto & elem : l->m_elements)
                {
                    list->m_elements.push_back(elem);
                }
            }
            push(list);
            break;
        }
        default:
            break;
    }
}
