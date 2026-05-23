#include <compiler/compiler.h>
using namespace pi::compiler;

void Compiler::compile_property(const std::shared_ptr<ast::Node> & node)
{
    auto e = std::dynamic_pointer_cast<ast::Property>(node);
    compile(e->m_object);

    auto prop = std::dynamic_pointer_cast<ast::Identifier>(e->m_property);
    std::shared_ptr<ast::String> str(new ast::String());
    str->m_value = prop->m_value;
    compile(str);
    emit(Code::OP_PROPERTY);
}
