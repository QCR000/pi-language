#include <compiler/compiler.h>
using namespace pi::compiler;

void Compiler::compile_foreach(const std::shared_ptr<ast::Node> & node)
{
    enter_layer();

    auto e = std::dynamic_pointer_cast<ast::Foreach>(node);
    compile(e->m_iterable);

    auto start_pos = emit(Code::OP_NEXT);
    auto jump_if_false_pos = emit(Code::OP_JUMP_FALSE, {0});

    // init value
    if (!e->m_value.empty())
    {
        auto name = e->m_value;
        auto symbol = m_symbol_table->resolve(name);
        if (!symbol)
        {
            symbol = m_symbol_table->define(name);
        }
        save(symbol);
    }

    // init key
    if (!e->m_key.empty())
    {
        auto name = e->m_key;
        auto symbol = m_symbol_table->resolve(name);
        if (!symbol)
        {
            symbol = m_symbol_table->define(name);
        }
        save(symbol);
    }
    else
    {
        emit(Code::OP_POP); // pop key
    }

    compile(e->m_body);
    auto jump_start_pos = emit(Code::OP_JUMP, {0});
    auto after_pos = emit(Code::OP_RESET);

    change_operand(jump_start_pos, start_pos);
    change_operand(jump_if_false_pos, after_pos);

    leave_layer(after_pos, start_pos);
}