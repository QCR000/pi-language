#include <compiler/compiler.h>
using namespace pi::compiler;

void Compiler::compile_prefix(const std::shared_ptr<ast::Node> & node)
{
    auto e = std::dynamic_pointer_cast<ast::Prefix>(node);
    compile(e->m_right);
    if (e->m_operator == "-")
    {
        emit(Code::OP_MINUS);
    }
    else if (e->m_operator == "~")
    {
        emit(Code::OP_TILDE);
    }
    else if (e->m_operator == "!")
    {
        emit(Code::OP_NOT);
    }
}