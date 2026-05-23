#include <compiler/compiler.h>
using namespace pi::compiler;

void Compiler::compile_method(const std::shared_ptr<ast::Node> & node)
{
    auto e = std::dynamic_pointer_cast<ast::Method>(node);
    compile(e->m_object);

    auto method = std::dynamic_pointer_cast<ast::Identifier>(e->m_method);
    std::shared_ptr<ast::String> str(new ast::String());
    str->m_value = method->m_value;
    compile(str);

    for (auto & arg : e->m_arguments)
    {
        compile(arg);
    }

    int operand = (int)e->m_arguments.size();
    emit(Code::OP_METHOD, {operand});
}