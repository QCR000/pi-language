#include <vm/vm.h>
using namespace pi::vm;

void VM::run_bit_logic_operation(Code::Opcode op)
{
    std::shared_ptr<Object> right = pop();
    std::shared_ptr<Object> left = pop();
    if (left->type() == Object::OBJECT_INTEGER && right->type() == Object::OBJECT_INTEGER)
    {
        auto l = std::dynamic_pointer_cast<object::Integer>(left);
        auto r = std::dynamic_pointer_cast<object::Integer>(right);
        switch (op)
        {
            case Code::OP_BIT_AND:
            {
                push_integer(l->m_value & r->m_value);
                break;
            }
            case Code::OP_BIT_OR:
            {
                push_integer(l->m_value | r->m_value);
                break;
            }
            case Code::OP_BIT_XOR:
            {
                push_integer(l->m_value ^ r->m_value);
                break;
            }
            default:
                break;
        }
    }
}

void VM::run_bit_shift_operation(Code::Opcode op)
{
    std::shared_ptr<Object> right = pop();
    std::shared_ptr<Object> left = pop();
    if (left->type() == Object::OBJECT_INTEGER && right->type() == Object::OBJECT_INTEGER)
    {
        auto l = std::dynamic_pointer_cast<object::Integer>(left);
        auto r = std::dynamic_pointer_cast<object::Integer>(right);
        switch (op)
        {
            case Code::OP_BIT_LSHIFT:
            {
                push_integer(l->m_value << r->m_value);
                break;
            }
            case Code::OP_BIT_RSHIFT:
            {
                push_integer(l->m_value >> r->m_value);
                break;
            }
            default:
                break;
        }
    }
}

