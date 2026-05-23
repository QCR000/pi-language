#pragma once

#include <iostream>
#include <map>
#include <vector>
#include <memory>
#include <compiler/symbol.h>

namespace pi
{
    namespace compiler
    {
        class SymbolTable
        {
        public:
            SymbolTable() = default;
            SymbolTable(const std::shared_ptr<SymbolTable> & outer);
            ~SymbolTable() = default;

            std::shared_ptr<Symbol> define(const string & name);
            std::shared_ptr<Symbol> define_free(const std::shared_ptr<Symbol> & free);
            std::shared_ptr<Symbol> define_builtin(const string & name, int index);
            std::shared_ptr<Symbol> resolve(const string & name);

            void show() const;

        public:
            std::map<string, std::shared_ptr<Symbol>> m_store;
            std::vector<std::shared_ptr<Symbol>> m_frees;
            std::shared_ptr<SymbolTable> m_outer;
            int m_num = 0;
        };
    }
}