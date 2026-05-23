#include <vm/vm.h>
using namespace pi::vm;

void VM::run_closure_operation(int idx)
{
    auto obj = m_constants[idx];
    auto cl = std::dynamic_pointer_cast<object::Closure>(obj);
    if (!cl)
    {
        push_error("not a function: %s", cl->name().c_str());
        return;
    }
    int num = cl->m_num_frees;
    cl->m_frees.resize(num);
    for (int i = 0; i < num; i++)
    {
        cl->m_frees[num - 1 - i] = pop();
    }

    num = cl->m_num_defaults;
    cl->m_defaults.resize(num);
    for (int i = 0; i < num; i++)
    {
        cl->m_defaults[num - 1 - i] = pop();
    }
    push(cl);
}