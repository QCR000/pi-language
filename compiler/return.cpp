#include <compiler/compiler.h>
using namespace pi::compiler;

void Compiler::compile_return(const std::shared_ptr<ast::Node> & node)
{
    auto e = std::dynamic_pointer_cast<ast::Return>(node);
    if (e->m_value)
    {
        compile(e->m_value);
    }
    else
    {
        emit(Code::OP_NULL);
    }
    emit(Code::OP_RETURN);
}