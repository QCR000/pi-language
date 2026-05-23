#include <compiler/compiler.h>
using namespace pi::compiler;

void Compiler::compile_bool(const std::shared_ptr<ast::Node> & node)
{
    auto e = std::dynamic_pointer_cast<ast::Bool>(node);
    if (e->m_value)
    {
        emit(Code::OP_TRUE);
    }
    else
    {
        emit(Code::OP_FALSE);
    }
}