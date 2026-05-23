#include <vm/vm.h>
using namespace pi::vm;

void VM::run_reset_operation()
{
    auto obj = pop();
    auto iterable = std::dynamic_pointer_cast<object::Iterable>(obj);
    if (!iterable)
    {
        push_error("%s is not an iterable object", obj->name().c_str());
        return;
    }
    iterable->reset();
}
