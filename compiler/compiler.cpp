#include <compiler/compiler.h>
using namespace pi::compiler;

Compiler::Compiler(const std::shared_ptr<SymbolTable> & symbol_table)
{
    m_symbol_table = symbol_table;

    std::shared_ptr<Scope> main_scope(new Scope());
    m_scope = main_scope;
}

void Compiler::compile(const std::shared_ptr<ast::Node> & node)
{
    switch (node->type())
    {
        case Node::NODE_PROGRAM:
        {
            compile_program(node);
            break;
        }
        case Node::NODE_EXPRESSION_STATEMENT:
        {
            compile_expression_statement(node);
            break;
        }
        case Node::NODE_INFIX:
        {
            compile_infix(node);
            break;
        }
        case Node::NODE_INTEGER:
        {
            compile_integer(node);
            break;
        }
        case Node::NODE_FLOAT:
        {
            compile_float(node);
            break;
        }
        case Node::NODE_PREFIX:
        {
            compile_prefix(node);
            break;
        }
        case Node::NODE_BOOL:
        {
            compile_bool(node);
            break;
        }
        case Node::NODE_NULL:
        {
            compile_null(node);
            break;
        }
        case Node::NODE_STRING:
        {
            compile_string(node);
            break;
        }
        case Node::NODE_IDENTIFIER:
        {
            compile_identifier(node);
            break;
        }
        case Node::NODE_ASSIGN:
        {
            compile_assign(node);
            break;
        }
        case Node::NODE_COMPOUND:
        {
            compile_compound(node);
            break;
        }
        case Node::NODE_POSTFIX:
        {
            compile_postfix(node);
            break;
        }
        case Node::NODE_TERNARY:
        {
            compile_ternary(node);
            break;
        }
        case Node::NODE_BLOCK:
        {
            compile_block(node);
            break;
        }
        case Node::NODE_IF:
        {
            compile_if(node);
            break;
        }
        case Node::NODE_WHILE:
        {
            compile_while(node);
            break;
        }
        case Node::NODE_BREAK:
        {
            auto pos = emit(Code::OP_JUMP, {0});
            m_layer->m_breaks.push_back(pos);
            break;
        }
        case Node::NODE_CONTINUE:
        {
            auto pos = emit(Code::OP_JUMP, {0});
            m_layer->m_continues.push_back(pos);
            break;
        }
        case Node::NODE_FOR:
        {
            compile_for(node);
            break;
        }
        case Node::NODE_FOREACH:
        {
            compile_foreach(node);
            break;
        }
        case Node::NODE_SWITCH:
        {
            compile_switch(node);
            break;
        }
        case Node::NODE_LIST:
        {
            compile_list(node);
            break;
        }
        case Node::NODE_HASH:
        {
            compile_hash(node);
            break;
        }
        case Node::NODE_INDEX:
        {
            compile_index(node);
            break;
        }
        case Node::NODE_PROPERTY:
        {
            compile_property(node);
            break;
        }
        case Node::NODE_IN:
        {
            compile_in(node);
            break;
        }
        case Node::NODE_FUNCTION:
        {
            compile_function(node);
            break;
        }
        case Node::NODE_RETURN:
        {
            compile_return(node);
            break;
        }
        case Node::NODE_CALL:
        {
            compile_call(node);
            break;
        }
        case Node::NODE_METHOD:
        {
            compile_method(node);
            break;
        }
        default:
        {
            throw std::logic_error("compile error: node type not support " + node->name());
        }
    }
}

int Compiler::emit(Code::Opcode op, const std::vector<int> & operands)
{
    std::shared_ptr<Instruction> ins(new Instruction());
    ins->make(op, operands);
    return m_scope->add(ins);
}

int Compiler::add_constant(const std::shared_ptr<Object> & obj)
{
    m_constants.push_back(obj);
    return (int)m_constants.size() - 1;
}

void Compiler::load(const std::shared_ptr<Symbol> & symbol)
{
    switch (symbol->m_scope)
    {
        case Symbol::SCOPE_FREE:
        {
            emit(Code::OP_GET_FREE, {symbol->m_index});
            break;
        }
        case Symbol::SCOPE_LOCAL:
        {
            emit(Code::OP_GET_LOCAL, {symbol->m_index});
            break;
        }
        case Symbol::SCOPE_GLOBAL:
        {
            emit(Code::OP_GET_GLOBAL, {symbol->m_index});
            break;
        }
        case Symbol::SCOPE_BUILTIN:
        {
            emit(Code::OP_GET_BUILTIN, {symbol->m_index});
            break;
        }
        default:
            break;
    }
}

void Compiler::save(const std::shared_ptr<Symbol> & symbol)
{
    switch (symbol->m_scope)
    {
        case Symbol::SCOPE_LOCAL:
        {
            emit(Code::OP_SET_LOCAL, {symbol->m_index});
            break;
        }
        case Symbol::SCOPE_GLOBAL:
        {
            emit(Code::OP_SET_GLOBAL, {symbol->m_index});
            break;
        }
        default:
            break;
    }
}

void Compiler::change_operand(int pos, int operand)
{
    m_scope->change_operand(pos, operand);
}

void Compiler::enter_layer()
{
    std::shared_ptr<Layer> layer(new Layer());
    layer->m_outer = m_layer;
    m_layer = layer;
}

void Compiler::leave_layer(int break_pos, int continue_pos)
{
    auto layer = m_layer;
    m_layer = layer->m_outer;

    // break 跳转处理
    for (auto pos : layer->m_breaks)
    {
        change_operand(pos, break_pos);
    }

    // continue 跳转处理
    for (auto pos : layer->m_continues)
    {
        change_operand(pos, continue_pos);
    }
}

void Compiler::enter_scope()
{
    std::shared_ptr<Scope> scope(new Scope());
    scope->m_outer = m_scope;
    m_scope = scope;

    std::shared_ptr<SymbolTable> symbol_table(new SymbolTable());
    symbol_table->m_outer = m_symbol_table;
    m_symbol_table = symbol_table;
}

std::shared_ptr<Scope> Compiler::leave_scope()
{
    auto scope = m_scope;
    m_scope = scope->m_outer;
    m_symbol_table = m_symbol_table->m_outer;
    return scope;
}

void Compiler::show()
{
    std::cout << "constants:" << std::endl;
    for (int i = 0; i < m_constants.size(); i++)
    {
        auto obj = m_constants[i];
        printf("\tconstants[%d]=%s\n", i, obj->str().c_str());
    }
    m_scope->show();
    m_symbol_table->show();
}
