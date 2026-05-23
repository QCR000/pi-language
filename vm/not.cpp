#include <vm/vm.h>
using namespace pi::vm;

void VM::run_not_operation()
{
    auto obj = pop();
    switch (obj->type())
    {
        case Object::OBJECT_NULL:
        {
            push_bool(true);
            break;
        }
        case Object::OBJECT_BOOL:
        {
            auto b = std::dynamic_pointer_cast<object::Bool>(obj);
            push_bool(!b->m_value);
            break;
        }
        default:
        {
            push_bool(false);
            break;
        }
    }
}