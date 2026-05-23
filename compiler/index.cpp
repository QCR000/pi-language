#include <compiler/compiler.h>
using namespace pi::compiler;

void Compiler::compile_index(const std::shared_ptr<ast::Node> & node)
{
    auto e = std::dynamic_pointer_cast<ast::Index>(node);
    compile(e->m_left);
    compile(e->m_index);
    emit(Code::OP_INDEX);
}
