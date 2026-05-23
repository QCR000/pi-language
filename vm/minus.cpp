#include <vm/vm.h>
using namespace pi::vm;

void VM::run_minus_operation()
{
    auto obj = pop();
    switch (obj->type())
    {
        case Object::OBJECT_INTEGER:
        {
            auto i = std::dynamic_pointer_cast<object::Integer>(obj);
            push_integer(-(i->m_value));
            break;
        }
        case Object::OBJECT_FLOAT:
        {
            auto f = std::dynamic_pointer_cast<object::Float>(obj);
            push_float(-(f->m_value));
            break;
        }
        default:
            break;
    }
}