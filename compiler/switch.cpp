#include <compiler/compiler.h>
using namespace pi::compiler;

void Compiler::compile_switch(const std::shared_ptr<ast::Node> & node)
{
    enter_layer();

    auto e = std::dynamic_pointer_cast<ast::Switch>(node);
    compile(e->m_value);
    auto symbol = m_symbol_table->define("_"); // 匿名变量
    save(symbol);
    for (auto & c : e->m_cases)
    {
        if (!c->m_default)
        {
            std::vector<int> jump_pos_list;
            for (auto & v : c->m_values)
            {
                load(symbol);
                compile(v);
                emit(Code::OP_EQ);
                auto pos = emit(Code::OP_JUMP_TRUE, {0});
                jump_pos_list.push_back(pos);
            }
            int jum_next_case = emit(Code::OP_JUMP, {0});
            int body_pos = m_scope->size();
            compile(c->m_body);
            for (auto pos : jump_pos_list)
            {
                change_operand(pos, body_pos);
            }
            int next_case_pos = m_scope->size();
            change_operand(jum_next_case, next_case_pos);
        }
    }
    for (auto & c : e->m_cases)
    {
        if (c->m_default)
        {
            compile(c->m_body);
        }
    }
    int after_pos = m_scope->size();

    leave_layer(after_pos, 0);
}