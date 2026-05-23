#include <vm/vm.h>
using namespace pi::vm;

void VM::run_logic_operation(Code::Opcode op)
{
    std::shared_ptr<Object> right = pop();
    std::shared_ptr<Object> left = pop();
    switch (left->type())
    {
        case Object::OBJECT_BOOL:
        {
            if (right->type() == Object::OBJECT_BOOL)
            {
                run_logic_bool_operation(op, left, right);
            }
            break;
        }
        default:
            break;
    }
}

void VM::run_logic_bool_operation(Code::Opcode op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right)
{
    auto l = std::dynamic_pointer_cast<object::Bool>(left);
    auto r = std::dynamic_pointer_cast<object::Bool>(right);
    switch (op)
    {
        case Code::OP_AND:
        {
            push_bool(l->m_value && r->m_value);
            break;
        }
        case Code::OP_OR:
        {
            push_bool(l->m_value || r->m_value);
            break;
        }
        default:
            break;
    }
}