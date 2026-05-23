#include <compiler/compiler.h>
using namespace pi::compiler;

void Compiler::compile_call(const std::shared_ptr<ast::Node> &node)
{
    auto e = std::dynamic_pointer_cast<ast::Call>(node);
    compile(e->m_function);
    for (auto & arg : e->m_arguments)
    {
        compile(arg);
    }
    int operand = (int)e->m_arguments.size();
    emit(Code::OP_CALL, {operand});
}
