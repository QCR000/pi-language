#include <compiler/compiler.h>
using namespace pi::compiler;

void Compiler::compile_compound(const std::shared_ptr<ast::Node> & node)
{
    auto e = std::dynamic_pointer_cast<ast::Compound>(node);
    compile(e->m_left);
    compile(e->m_right);

    string op = e->m_operator.substr(0, e->m_operator.size() - 1);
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
    switch (e->m_left->type())
    {
        case Node::NODE_IDENTIFIER:
        {
            compile_assign_identifier(e->m_left);
            break;
        }
        case Node::NODE_INDEX:
        {
            compile_assign_index(e->m_left);
            break;
        }
        case Node::NODE_PROPERTY:
        {
            compile_assign_property(e->m_left);
            break;
        }
        default:
            break;
    }
}
