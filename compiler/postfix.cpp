#include <compiler/compiler.h>
using namespace pi::compiler;

void Compiler::compile_postfix(const std::shared_ptr<ast::Node> & node)
{
    auto e = std::dynamic_pointer_cast<ast::Postfix>(node);
    compile(e->m_left);
    if (e->m_operator == "++")
    {
        emit(Code::OP_INCREASE);
    }
    else if (e->m_operator == "--")
    {
        emit(Code::OP_DECREASE);
    }
    switch (e->m_left->type())
    {
        case Node::NODE_IDENTIFIER:
        {
            compile_assign_identifier(e->m_left);
            break;
        }
        case Node::NODE_INDEX:
        {
            compile_assign_index(e->m_left);
            break;
        }
        case Node::NODE_PROPERTY:
        {
            compile_assign_property(e->m_left);
            break;
        }
        default:
            break;
    }
}