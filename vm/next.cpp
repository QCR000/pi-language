#include <vm/vm.h>
using namespace pi::vm;

void VM::run_next_operation()
{
    auto obj = top();
    auto iterable = std::dynamic_pointer_cast<object::Iterable>(obj);
    if (!iterable)
    {
        push_error("%s is not an iterable object", obj->name().c_str());
        return;
    }
    auto pair = iterable->next();
    if (pair.first)
    {
        push(pair.first);
        push(pair.second);
        push_bool(true);
    }
    else
    {
        push_bool(false);
    }
}
