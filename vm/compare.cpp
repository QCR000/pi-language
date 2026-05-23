#include <vm/vm.h>
using namespace pi::vm;

void VM::run_compare_operation(Code::Opcode op)
{
    std::shared_ptr<Object> right = pop();
    std::shared_ptr<Object> left = pop();
    switch (left->type())
    {
        case Object::OBJECT_BOOL:
        {
            if (right->type() == Object::OBJECT_BOOL)
            {
                run_compare_bool_operation(op, left, right);
            }
            else
            {
                run_compare_diff_type_operation(op, left, right);
            }
            break;
        }
        case Object::OBJECT_INTEGER:
        {
            if (right->type() == Object::OBJECT_INTEGER)
            {
                run_compare_integer_operation(op, left, right);
            }
            else if (right->type() == Object::OBJECT_FLOAT)
            {
                run_compare_float_operation(op, cast_from_integer_to_float(left), right);
            }
            else
            {
                run_compare_diff_type_operation(op, left, right);
            }
            break;
        }
        case Object::OBJECT_FLOAT:
        {
            if (right->type() == Object::OBJECT_FLOAT)
            {
                run_compare_float_operation(op, left, right);
            }
            else if (right->type() == Object::OBJECT_INTEGER)
            {
                run_compare_float_operation(op, left, cast_from_integer_to_float(right));
            }
            else
            {
                run_compare_diff_type_operation(op, left, right);
            }
            break;
        }
        case Object::OBJECT_STRING:
        {
            if (right->type() == Object::OBJECT_STRING)
            {
                run_compare_string_operation(op, left, right);
            }
            else
            {
                run_compare_diff_type_operation(op, left, right);
            }
            break;
        }
        case Object::OBJECT_NULL:
        {
            if (right->type() == Object::OBJECT_NULL)
            {
                run_compare_null_operation(op, left, right);
            }
            else
            {
                run_compare_diff_type_operation(op, left, right);
            }
            break;
        }
        default:
            break;
    }
}

void VM::run_compare_bool_operation(Code::Opcode op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right)
{
    auto l = std::dynamic_pointer_cast<object::Bool>(left);
    auto r = std::dynamic_pointer_cast<object::Bool>(right);
    switch (op)
    {
        case Code::OP_EQ:
        {
            push_bool(l->m_value == r->m_value);
            break;
        }
        case Code::OP_NE:
        {
            push_bool(l->m_value != r->m_value);
            break;
        }
        default:
            break;
    }
}

void VM::run_compare_integer_operation(Code::Opcode op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right)
{
    auto l = std::dynamic_pointer_cast<object::Integer>(left);
    auto r = std::dynamic_pointer_cast<object::Integer>(right);
    switch (op)
    {
        case Code::OP_LT:
        {
            push_bool(l->m_value < r->m_value);
            break;
        }
        case Code::OP_LE:
        {
            push_bool(l->m_value <= r->m_value);
            break;
        }
        case Code::OP_GT:
        {
            push_bool(l->m_value > r->m_value);
            break;
        }
        case Code::OP_GE:
        {
            push_bool(l->m_value >= r->m_value);
            break;
        }
        case Code::OP_EQ:
        {
            push_bool(l->m_value == r->m_value);
            break;
        }
        case Code::OP_NE:
        {
            push_bool(l->m_value != r->m_value);
            break;
        }
        default:
            break;
    }
}

void VM::run_compare_float_operation(Code::Opcode op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right)
{
    auto l = std::dynamic_pointer_cast<object::Float>(left);
    auto r = std::dynamic_pointer_cast<object::Float>(right);
    switch (op)
    {
        case Code::OP_LT:
        {
            push_bool(l->m_value < r->m_value);
            break;
        }
        case Code::OP_LE:
        {
            push_bool(l->m_value <= r->m_value);
            break;
        }
        case Code::OP_GT:
        {
            push_bool(l->m_value > r->m_value);
            break;
        }
        case Code::OP_GE:
        {
            push_bool(l->m_value >= r->m_value);
            break;
        }
        case Code::OP_EQ:
        {
            push_bool(l->m_value == r->m_value);
            break;
        }
        case Code::OP_NE:
        {
            push_bool(l->m_value != r->m_value);
            break;
        }
        default:
            break;
    }
}

void VM::run_compare_string_operation(Code::Opcode op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right)
{
    auto l = std::dynamic_pointer_cast<object::String>(left);
    auto r = std::dynamic_pointer_cast<object::String>(right);
    switch (op)
    {
        case Code::OP_LT:
        {
            push_bool(l->m_value < r->m_value);
            break;
        }
        case Code::OP_LE:
        {
            push_bool(l->m_value <= r->m_value);
            break;
        }
        case Code::OP_GT:
        {
            push_bool(l->m_value > r->m_value);
            break;
        }
        case Code::OP_GE:
        {
            push_bool(l->m_value >= r->m_value);
            break;
        }
        case Code::OP_EQ:
        {
            push_bool(l->m_value == r->m_value);
            break;
        }
        case Code::OP_NE:
        {
            push_bool(l->m_value != r->m_value);
            break;
        }
        default:
            break;
    }
}

void VM::run_compare_null_operation(Code::Opcode op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right)
{
    switch (op)
    {
        case Code::OP_EQ:
        {
            push_bool(true);
            break;
        }
        case Code::OP_NE:
        {
            push_bool(false);
            break;
        }
        default:
            break;
    }
}

void VM::run_compare_diff_type_operation(Code::Opcode op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right)
{
    switch (op)
    {
        case Code::OP_EQ:
        {
            push_bool(false);
            break;
        }
        case Code::OP_NE:
        {
            push_bool(true);
            break;
        }
        default:
            break;
    }
}
