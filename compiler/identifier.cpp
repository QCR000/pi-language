#include <compiler/compiler.h>
using namespace pi::compiler;

void Compiler::compile_identifier(const std::shared_ptr<ast::Node> & node)
{
    auto e = std::dynamic_pointer_cast<ast::Identifier>(node);
    auto symbol = m_symbol_table->resolve(e->m_value);
    if (!symbol)
    {
        throw std::logic_error("undefined variable: " + e->m_value);
    }
    load(symbol);
}