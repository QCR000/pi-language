#include <vm/vm.h>
using namespace pi::vm;

void VM::run_list_operation(int num)
{
    std::shared_ptr<object::List> obj(new object::List());
    obj->m_elements.resize(num);
    for (int i = 0; i < num; i++)
    {
        obj->m_elements[num - i - 1] = pop();
    }
    push(obj);
}
