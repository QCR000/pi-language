#include <vm/vm.h>
using namespace pi::vm;

void VM::run_decrease_operation()
{
    auto obj = pop();
    switch (obj->type())
    {
        case Object::OBJECT_INTEGER:
        {
            auto i = std::dynamic_pointer_cast<object::Integer>(obj);
            push_integer(i->m_value - 1);
            break;
        }
        case Object::OBJECT_FLOAT:
        {
            auto f = std::dynamic_pointer_cast<object::Float>(obj);
            push_float(f->m_value - 1);
            break;
        }
        default:
            break;
    }
}