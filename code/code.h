#pragma once

#include <vector>
#include <map>
#include <stdexcept>
#include <string>
using std::string;

namespace pi
{
    namespace code
    {
        class Code
        {
        public:
            enum Opcode
            {
                OP_LOAD = 0,
                OP_ADD,
                OP_SUB,
                OP_MUL,
                OP_DIV,
                OP_MOD,
                OP_POP,
                OP_MINUS,
                OP_TILDE,
                OP_BIT_AND,
                OP_BIT_OR,
                OP_BIT_XOR,
                OP_BIT_LSHIFT,
                OP_BIT_RSHIFT,
                OP_TRUE,
                OP_FALSE,
                OP_LT,
                OP_LE,
                OP_GT,
                OP_GE,
                OP_EQ,
                OP_NE,
                OP_AND,
                OP_OR,
                OP_NOT,
                OP_NULL,
                OP_GET_GLOBAL,
                OP_SET_GLOBAL,
                OP_INCREASE,
                OP_DECREASE,
                OP_JUMP,
                OP_JUMP_TRUE,
                OP_JUMP_FALSE,
                OP_LIST,
                OP_HASH,
                OP_INDEX,
                OP_INDEX_ASSIGN,
                OP_PROPERTY,
                OP_PROPERTY_ASSIGN,
                OP_IN,
                OP_GET_LOCAL,
                OP_SET_LOCAL,
                OP_RETURN,
                OP_CALL,
                OP_CLOSURE,
                OP_GET_FREE,
                OP_GET_BUILTIN,
                OP_METHOD,
                OP_NEXT,
                OP_RESET,
            };

            Code() = default;
            ~Code() = default;

            static Code & lookup(Opcode op);

        public:
            string m_name;
            std::vector<int> m_operand_widths;
            static std::map<Opcode, Code> m_codes;
        };
    }
}