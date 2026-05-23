#include <compiler/compiler.h>
using namespace pi::compiler;

void Compiler::compile_while(const std::shared_ptr<ast::Node> & node)
{
    enter_layer();

    auto e = std::dynamic_pointer_cast<ast::While>(node);
    int start_pos = m_scope->size();

    compile(e->m_condition);
    int jump_if_false_pos = emit(Code::OP_JUMP_FALSE, {0});

    compile(e->m_body);

    int jump_start_pos = emit(Code::OP_JUMP, {0});
    change_operand(jump_start_pos, start_pos);

    int after_pos = m_scope->size();
    change_operand(jump_if_false_pos, after_pos);

    leave_layer(after_pos, start_pos);
}