#pragma once

#include <string>
using std::string;

namespace pi
{
    namespace compiler
    {
        class Symbol
        {
        public:
            enum Scope
            {
                SCOPE_FREE = 0,
                SCOPE_LOCAL,
                SCOPE_GLOBAL,
                SCOPE_BUILTIN,
            };
            Symbol() = default;
            ~Symbol() = default;

            void show() const
            {
                std::cout << "name=" << m_name;
                switch (m_scope)
                {
                    case SCOPE_FREE:
                    {
                        std::cout << "\tscope=free";
                        break;
                    }
                    case SCOPE_LOCAL:
                    {
                        std::cout << "\tscope=local";
                        break;
                    }
                    case SCOPE_GLOBAL:
                    {
                        std::cout << "\tscope=global";
                        break;
                    }
                    case SCOPE_BUILTIN:
                    {
                        std::cout << "\tscope=builtin";
                        break;
                    }
                    default:
                        break;
                }
                std::cout << "\tindex=" << m_index << std::endl;
            }

        public:
            string m_name;
            Scope m_scope;
            int m_index;
        };
    }
}