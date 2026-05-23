#include <compiler/compiler.h>
using namespace pi::compiler;

void Compiler::compile_block(const std::shared_ptr<ast::Node> & node)
{
    auto e = std::dynamic_pointer_cast<ast::Block>(node);
    for (auto & stmt : e->m_statements)
    {
        compile(stmt);
    }
}
