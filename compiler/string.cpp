#include <compiler/compiler.h>
using namespace pi::compiler;

void Compiler::compile_string(const std::shared_ptr<ast::Node> & node)
{
    auto e = std::dynamic_pointer_cast<ast::String>(node);
    std::shared_ptr<object::String> obj(new object::String(e->m_value));
    auto idx = add_constant(obj);
    emit(Code::OP_LOAD, {idx});
}
