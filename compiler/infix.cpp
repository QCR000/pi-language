#include <compiler/compiler.h>
using namespace pi::compiler;

void Compiler::compile_infix(const std::shared_ptr<ast::Node> & node)
{
    auto e = std::dynamic_pointer_cast<ast::Infix>(node);
    compile(e->m_left);
    compile(e->m_right);

    string op = e->m_operator;
    if (op == "+")
    {
        emit(Code::OP_ADD);
    }
    else if (op == "-")
    {
        emit(Code::OP_SUB);
    }
    else if (op == "*")
    {
        emit(Code::OP_MUL);
    }
    else if (op == "/")
    {
        emit(Code::OP_DIV);
    }
    else if (op == "%")
    {
        emit(Code::OP_MOD);
    }
    else if (op == "&")
    {
        emit(Code::OP_BIT_AND);
    }
    else if (op == "|")
    {
        emit(Code::OP_BIT_OR);
    }
    else if (op == "^")
    {
        emit(Code::OP_BIT_XOR);
    }
    else if (op == "<<")
    {
        emit(Code::OP_BIT_LSHIFT);
    }
    else if (op == ">>")
    {
        emit(Code::OP_BIT_RSHIFT);
    }
    else if (op == "<")
    {
        emit(Code::OP_LT);
    }
    else if (op == "<=")
    {
        emit(Code::OP_LE);
    }
    else if (op == ">")
    {
        emit(Code::OP_GT);
    }
    else if (op == ">=")
    {
        emit(Code::OP_GE);
    }
    else if (op == "==")
    {
        emit(Code::OP_EQ);
    }
    else if (op == "!=")
    {
        emit(Code::OP_NE);
    }
    else if (op == "&&")
    {
        emit(Code::OP_AND);
    }
    else if (op == "||")
    {
        emit(Code::OP_OR);
    }
}
