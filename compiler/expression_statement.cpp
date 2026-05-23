#include <compiler/compiler.h>
using namespace pi::compiler;

void Compiler::compile_expression_statement(const std::shared_ptr<ast::Node> & node)
{
    auto e = std::dynamic_pointer_cast<ast::ExpressionStatement>(node);
    compile(e->m_expression);
    switch (e->m_expression->type())
    {
        case Node::NODE_ASSIGN:
        case Node::NODE_COMPOUND:
        case Node::NODE_IF:
        case Node::NODE_WHILE:
        case Node::NODE_FOR:
        case Node::NODE_FOREACH:
        case Node::NODE_SWITCH:
        case Node::NODE_FUNCTION:
            break;
        default:
        {
            emit(Code::OP_POP);
        }
    }
}