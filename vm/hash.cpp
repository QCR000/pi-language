#include <vm/vm.h>
using namespace pi::vm;

void VM::run_hash_operation(int num)
{
    std::shared_ptr<object::Hash> obj(new object::Hash());
    for (int i = 0; i < num; i++)
    {
        auto val = pop();
        auto key = pop();
        HashPair pair;
        pair.m_key = key;
        pair.m_value = val;
        auto hashable = std::dynamic_pointer_cast<object::Hashable>(key);
        if (!hashable)
        {
            push_error("hash key not support hashable: %s", key->name().c_str());
            return;
        }
        obj->m_pairs[hashable->hash()] = pair;
    }
    push(obj);
}
