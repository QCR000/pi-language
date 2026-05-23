#include <compiler/compiler.h>
using namespace pi::compiler;

void Compiler::compile_hash(const std::shared_ptr<ast::Node> & node)
{
    auto e = std::dynamic_pointer_cast<ast::Hash>(node);
    for (auto & pair : e->m_pairs)
    {
        compile(pair.first);
        compile(pair.second);
    }
    int operand = (int)e->m_pairs.size();
    emit(Code::OP_HASH, {operand});
}