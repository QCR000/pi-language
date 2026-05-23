#include <compiler/compiler.h>
using namespace pi::compiler;

void Compiler::compile_ternary(const std::shared_ptr<ast::Node> & node)
{
    auto e = std::dynamic_pointer_cast<ast::Ternary>(node);
    compile(e->m_condition);

    int jump_if_false_pos = emit(Code::OP_JUMP_FALSE, {0});

    compile(e->m_if_true);
    int true_pos = emit(Code::OP_JUMP, {0});

    int false_pos = m_scope->size();
    compile(e->m_if_false);

    int after_pos = m_scope->size();
    change_operand(jump_if_false_pos, false_pos);
    change_operand(true_pos, after_pos);
}