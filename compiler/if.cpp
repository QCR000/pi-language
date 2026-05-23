#include <compiler/compiler.h>
using namespace pi::compiler;

void Compiler::compile_if(const std::shared_ptr<ast::Node> & node)
{
    auto e = std::dynamic_pointer_cast<ast::If>(node);
    std::vector<int> jump_pos_list;
    for (auto & scenario : e->m_scenarios)
    {
        compile(scenario->m_condition);
        int jump_if_false_pos = emit(Code::OP_JUMP_FALSE, {0});

        compile(scenario->m_body);
        int jump_pos = emit(Code::OP_JUMP, {0});
        jump_pos_list.push_back(jump_pos);

        int next_scenario_pos = m_scope->size();
        change_operand(jump_if_false_pos, next_scenario_pos);
    }
    int after_if_pos = m_scope->size();
    for (auto pos : jump_pos_list)
    {
        change_operand(pos, after_if_pos);
    }
}