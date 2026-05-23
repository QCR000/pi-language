#include <vm/vm.h>
using namespace pi::vm;

void VM::run_method_operation(int num)
{
    std::vector<std::shared_ptr<Object>> args;
    args.resize(num);
    for (int i = 0; i < num; i++)
    {
        args[num - 1 - i] = pop();
    }
    auto method = pop();
    auto obj = pop();

    switch (obj->type())
    {
        case Object::OBJECT_STRING:
        {
            run_string_method_operation(obj, method, args);
            break;
        }
        case Object::OBJECT_LIST:
        {
            run_list_method_operation(obj, method, args);
            break;
        }
        case Object::OBJECT_HASH:
        {
            run_hash_method_operation(obj, method, args);
            break;
        }
        default:
            break;
    }
}

void VM::run_string_method_operation(const std::shared_ptr<Object> & obj, const std::shared_ptr<Object> & method, const std::vector<std::shared_ptr<Object>> & args)
{
    auto o = std::dynamic_pointer_cast<object::String>(obj);
    auto m = std::dynamic_pointer_cast<object::String>(method);
    auto ret = o->call(m->m_value, args);
    push(ret);
}

void VM::run_list_method_operation(const std::shared_ptr<Object> & obj, const std::shared_ptr<Object> & method, const std::vector<std::shared_ptr<Object>> & args)
{
    auto o = std::dynamic_pointer_cast<object::List>(obj);
    auto m = std::dynamic_pointer_cast<object::String>(method);
    auto ret = o->call(m->m_value, args);
    push(ret);
}

void VM::run_hash_method_operation(const std::shared_ptr<Object> & obj, const std::shared_ptr<Object> & method, const std::vector<std::shared_ptr<Object>> & args)
{
    auto o = std::dynamic_pointer_cast<object::Hash>(obj);
    auto m = std::dynamic_pointer_cast<object::String>(method);
    auto ret = o->call(m->m_value, args);
    push(ret);
}