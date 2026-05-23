#include <compiler/compiler.h>
using namespace pi::compiler;

void Compiler::compile_function(const std::shared_ptr<ast::Node> & node)
{
    enter_scope();
    auto e = std::dynamic_pointer_cast<ast::Function>(node);
    for (auto & param : e->m_parameters)
    {
        m_symbol_table->define(param->m_value);
    }
    compile(e->m_body);
    auto ins = m_scope->last();
    if (ins)
    {
        if (ins->opcode() != Code::OP_RETURN)
        {
            emit(Code::OP_NULL);
            emit(Code::OP_RETURN);
        }
    }
    else
    {
        emit(Code::OP_NULL);
        emit(Code::OP_RETURN);
    }
    int locals = m_symbol_table->m_num;
    auto frees = m_symbol_table->m_frees;
    auto scope = leave_scope();

    // default parameters
    for (auto & pair : e->m_defaults)
    {
        compile(pair.second);
    }

    // free variables
    for (auto & free : frees)
    {
        load(free);
    }

    std::shared_ptr<object::Closure> cl(new object::Closure());
    cl->m_instructions.swap(scope->m_instructions);
    cl->m_num_params = (int)e->m_parameters.size();
    cl->m_num_locals = locals;
    cl->m_num_frees = (int)frees.size();
    cl->m_num_defaults = (int)e->m_defaults.size();

    auto idx = add_constant(cl);
    emit(Code::OP_CLOSURE, {idx});
}