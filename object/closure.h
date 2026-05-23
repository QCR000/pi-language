#pragma once

#include <object/object.h>
#include <code/instruction.h>
using namespace pi::code;

namespace pi
{
    namespace object
    {
        class Closure : public Object
        {
        public:
            Closure() : Object(OBJECT_CLOSURE) {}
            ~Closure() {}

            virtual string str() const
            {
                return "<closure>";
            }

        public:
            std::vector<std::shared_ptr<Instruction>> m_instructions;
            std::vector<std::shared_ptr<Object>> m_frees;
            std::vector<std::shared_ptr<Object>> m_defaults;
            int m_num_params;
            int m_num_locals;
            int m_num_frees;
            int m_num_defaults;
        };
    }
}