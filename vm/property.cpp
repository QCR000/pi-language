#include <vm/vm.h>
using namespace pi::vm;

void VM::run_property_operation()
{
    auto prop = pop();
    auto left = pop();
    switch (left->type())
    {
        case Object::OBJECT_HASH:
        {
            if (prop->type() == Object::OBJECT_STRING)
            {
                run_hash_property_operation(left, prop);
            }
            break;
        }
        default:
            break;
    }
}

void VM::run_hash_property_operation(const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & prop)
{
    run_hash_index_operation(left, prop);
}

void VM::run_property_assign_operation()
{
    auto prop = pop();
    auto left = pop();
    auto value = pop();
    switch (left->type())
    {
        case Object::OBJECT_HASH:
        {
            if (prop->type() == Object::OBJECT_STRING)
            {
                run_hash_property_assign_operation(left, prop, value);
            }
            break;
        }
        default:
            break;
    }
}

void VM::run_hash_property_assign_operation(const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & prop, const std::shared_ptr<Object> & value)
{
    run_hash_index_assign_operation(left, prop, value);
}