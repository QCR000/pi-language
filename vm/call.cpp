#include <vm/vm.h>
using namespace pi::vm;

void VM::run_call_operation(int num)
{
    auto fn = m_stack[m_stack.size() - 1 - num];
    switch (fn->type())
    {
        case Object::OBJECT_CLOSURE:
        {
            run_call_closure(fn, num);
            break;
        }
        case Object::OBJECT_BUILTIN:
        {
            run_call_builtin(fn, num);
            break;
        }
        default:
            break;
    }
}

void VM::run_call_closure(const std::shared_ptr<Object> & fn, int num)
{
    auto cl = std::dynamic_pointer_cast<object::Closure>(fn);
    if (num > cl->m_num_params || num + cl->m_num_defaults < cl->m_num_params)
    {
        throw std::logic_error("call function error: wrong number of arguments");
    }
    std::shared_ptr<Frame> frame(new Frame());
    frame->m_cl = cl;
    frame->m_base_pointer = (int)m_stack.size() - num;

    // need to pass extra parameters
    int extra = cl->m_num_params - num;
    for (int i = 0; i < extra; i++)
    {
        auto obj = cl->m_defaults[cl->m_defaults.size() - 1 - i];
        push(obj);
    }

    push_frame(frame);
    m_stack.resize(frame->m_base_pointer + cl->m_num_locals);
}

void VM::run_call_builtin(const std::shared_ptr<Object> & fn, int num)
{
    auto bt = std::dynamic_pointer_cast<object::Builtin>(fn);
    std::vector<std::shared_ptr<object::Object>> args;
    args.resize(num);
    for (int i = 0; i < num; i++)
    {
        args[num - 1 - i] = pop();
    }
    pop(); // pop the builtin function
    auto obj = bt->call(args);
    push(obj);
}