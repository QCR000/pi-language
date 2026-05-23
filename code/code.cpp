#include <code/code.h>
using namespace pi::code;

std::map<Code::Opcode, Code> Code::m_codes = {
    {OP_LOAD,           Code{"op_load", {2}}},
    {OP_ADD,            Code{"op_add", {}}},
    {OP_SUB,            Code{"op_sub", {}}},
    {OP_MUL,            Code{"op_mul", {}}},
    {OP_DIV,            Code{"op_div", {}}},
    {OP_MOD,            Code{"op_mod", {}}},
    {OP_POP,            Code{"op_pop", {}}},
    {OP_MINUS,          Code{"op_minus", {}}},
    {OP_TILDE,          Code{"op_tilde", {}}},
    {OP_BIT_AND,        Code{"op_bit_and", {}}},
    {OP_BIT_OR,         Code{"op_bit_or", {}}},
    {OP_BIT_XOR,        Code{"op_bit_xor", {}}},
    {OP_BIT_LSHIFT,     Code{"op_bit_lshift", {}}},
    {OP_BIT_RSHIFT,     Code{"op_bit_rshift", {}}},
    {OP_TRUE,           Code{"op_true", {}}},
    {OP_FALSE,          Code{"op_false", {}}},
    {OP_LT,             Code{"op_lt", {}}},
    {OP_LE,             Code{"op_le", {}}},
    {OP_GT,             Code{"op_gt", {}}},
    {OP_GE,             Code{"op_ge", {}}},
    {OP_EQ,             Code{"op_eq", {}}},
    {OP_NE,             Code{"op_ne", {}}},
    {OP_AND,            Code{"op_and", {}}},
    {OP_OR,             Code{"op_or", {}}},
    {OP_NOT,            Code{"op_not", {}}},
    {OP_NULL,           Code{"op_null", {}}},
    {OP_GET_GLOBAL,     Code{"op_get_global", {2}}},
    {OP_SET_GLOBAL,     Code{"op_set_global", {2}}},
    {OP_INCREASE,       Code{"op_increase", {}}},
    {OP_DECREASE,       Code{"op_decrease", {}}},
    {OP_JUMP,           Code{"op_jump", {2}}},
    {OP_JUMP_TRUE,      Code{"op_jump_true", {2}}},
    {OP_JUMP_FALSE,     Code{"op_jump_false", {2}}},
    {OP_LIST,           Code{"op_list", {2}}},
    {OP_HASH,           Code{"op_hash", {2}}},
    {OP_INDEX,          Code{"op_index", {}}},
    {OP_INDEX_ASSIGN,   Code{"op_index_assign", {}}},
    {OP_PROPERTY,       Code{"op_property", {}}},
    {OP_PROPERTY_ASSIGN,Code{"op_property_assign", {}}},
    {OP_IN,             Code{"op_in", {}}},
    {OP_GET_LOCAL,      Code{"op_get_local", {1}}},
    {OP_SET_LOCAL,      Code{"op_set_local", {1}}},
    {OP_RETURN,         Code{"op_return", {}}},
    {OP_CALL,           Code{"op_call", {1}}},
    {OP_CLOSURE,        Code{"op_closure", {2}}},
    {OP_GET_FREE,       Code{"op_get_free", {1}}},
    {OP_GET_BUILTIN,    Code{"op_get_builtin", {1}}},
    {OP_METHOD,         Code{"op_method", {1}}},
    {OP_NEXT,           Code{"op_next", {}}},
    {OP_RESET,          Code{"op_reset", {}}},
};

Code & Code::lookup(Opcode op)
{
    auto it = m_codes.find(op);
    if (it == m_codes.end())
    {
        throw std::logic_error("opcode undefined: " + std::to_string(op));
    }
    return it->second;
}
