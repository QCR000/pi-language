#include <compiler/compiler.h>
using namespace pi::compiler;

void Compiler::compile_assign(const std::shared_ptr<ast::Node> & node)
{
    auto e = std::dynamic_pointer_cast<ast::Assign>(node);
    switch (e->m_name->type())
    {
        case Node::NODE_IDENTIFIER:
        {
            compile(e->m_value);
            compile_assign_identifier(e->m_name);
            break;
        }
        case Node::NODE_INDEX:
        {
            compile(e->m_value);
            compile_assign_index(e->m_name);
            break;
        }
        case Node::NODE_PROPERTY:
        {
            compile(e->m_value);
            compile_assign_property(e->m_name);
        }
        default:
            break;
    }
}

void Compiler::compile_assign_identifier(const std::shared_ptr<ast::Node> & node)
{
    auto name = std::dynamic_pointer_cast<ast::Identifier>(node);
    auto symbol = m_symbol_table->resolve(name->m_value);
    if (!symbol)
    {
        symbol = m_symbol_table->define(name->m_value);
    }
    save(symbol);
}

void Compiler::compile_assign_index(const std::shared_ptr<ast::Node> & node)
{
    auto e = std::dynamic_pointer_cast<ast::Index>(node);
    compile(e->m_left);
    compile(e->m_index);
    emit(Code::OP_INDEX_ASSIGN);
}

void Compiler::compile_assign_property(const std::shared_ptr<ast::Node> & node)
{
    auto e = std::dynamic_pointer_cast<ast::Property>(node);
    compile(e->m_object);

    auto prop = std::dynamic_pointer_cast<ast::Identifier>(e->m_property);
    std::shared_ptr<ast::String> str(new ast::String());
    str->m_value = prop->m_value;
    compile(str);

    emit(Code::OP_PROPERTY_ASSIGN);
}