#include <compiler/compiler.h>
using namespace pi::compiler;

void Compiler::compile_in(const std::shared_ptr<ast::Node> & node)
{
    auto e = std::dynamic_pointer_cast<ast::In>(node);
    compile(e->m_left);
    compile(e->m_right);
    emit(Code::OP_IN);
}