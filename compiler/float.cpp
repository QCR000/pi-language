#include <compiler/compiler.h>
using namespace pi::compiler;

void Compiler::compile_float(const std::shared_ptr<ast::Node> & node)
{
    auto e = std::dynamic_pointer_cast<ast::Float>(node);
    std::shared_ptr<object::Float> obj(new object::Float(e->m_value));
    auto idx = add_constant(obj);
    emit(Code::OP_LOAD, {idx});
}
