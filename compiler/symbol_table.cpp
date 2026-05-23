#include <compiler/symbol_table.h>
using namespace pi::compiler;

SymbolTable::SymbolTable(const std::shared_ptr<SymbolTable> & outer)
{
    m_outer = outer;
}

std::shared_ptr<Symbol> SymbolTable::define(const string & name)
{
    std::shared_ptr<Symbol> sym(new Symbol());
    sym->m_name = name;
    if (m_outer)
    {
        sym->m_scope = Symbol::SCOPE_LOCAL;
    }
    else
    {
        sym->m_scope = Symbol::SCOPE_GLOBAL;
    }
    sym->m_index = m_num++;
    m_store[name] = sym;
    return sym;
}

std::shared_ptr<Symbol> SymbolTable::define_free(const std::shared_ptr<Symbol> & free)
{
    std::shared_ptr<Symbol> symbol(new Symbol());
    symbol->m_name = free->m_name;
    symbol->m_scope = Symbol::SCOPE_FREE;
    symbol->m_index = (int)m_frees.size();
    m_store[free->m_name] = symbol;

    m_frees.push_back(free);
    return symbol;
}

std::shared_ptr<Symbol> SymbolTable::define_builtin(const string & name, int index)
{
    std::shared_ptr<Symbol> symbol(new Symbol());
    symbol->m_name = name;
    symbol->m_scope = Symbol::SCOPE_BUILTIN;
    symbol->m_index = index;
    m_store[name] = symbol;
    return symbol;
}

std::shared_ptr<Symbol> SymbolTable::resolve(const string & name)
{
    auto it = m_store.find(name);
    if (it == m_store.end())
    {
        if (m_outer)
        {
            auto obj = m_outer->resolve(name);
            if (!obj)
            {
                return nullptr;
            }
            if (obj->m_scope == Symbol::SCOPE_GLOBAL || obj->m_scope == Symbol::SCOPE_BUILTIN)
            {
                return obj;
            }
            auto free = define_free(obj);
            return free;
        }
        return nullptr;
    }
    return it->second;
}

void SymbolTable::show() const
{
    std::cout << "symbol table:" << std::endl;
    for (auto & elem : m_store)
    {
        std::cout << "\t";
        elem.second->show();
    }
    std::cout << std::endl;
}
