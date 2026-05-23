#pragma once

#include <iostream>
#include <vector>
#include <memory>
#include <code/instruction.h>
using namespace pi::code;

namespace pi
{
    namespace compiler
    {
        class Scope
        {
        public:
            Scope() = default;
            ~Scope() = default;

            int add(const std::shared_ptr<Instruction> & ins);
            int size() const;
            void change_operand(int pos, int operand);
            std::shared_ptr<Instruction> last() const;
            void show() const;

        public:
            std::vector<std::shared_ptr<Instruction>> m_instructions;
            std::shared_ptr<Scope> m_outer;
        };
    }
}