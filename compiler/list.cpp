#include <compiler/compiler.h>
using namespace pi::compiler;

void Compiler::compile_list(const std::shared_ptr<ast::Node> & node)
{
    auto e = std::dynamic_pointer_cast<ast::List>(node);
    for (auto & elem : e->m_elements)
    {
        compile(elem);
    }
    int operand = (int)e->m_elements.size();
    emit(Code::OP_LIST, {operand});
}