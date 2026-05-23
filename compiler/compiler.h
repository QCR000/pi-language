#pragma once

#include <vector>
#include <memory>
#include <stdexcept>

#include <ast/header.h>
using namespace pi;
using namespace pi::ast;

#include <object/header.h>
using namespace pi::object;

#include <code/instruction.h>
using namespace pi::code;

#include <compiler/symbol_table.h>
#include <compiler/layer.h>
#include <compiler/scope.h>

namespace pi
{
    namespace compiler
    {
        class Compiler
        {
        public:
            Compiler() = delete;
            Compiler(const std::shared_ptr<SymbolTable> & symbol_table);
            ~Compiler() = default;

            void compile(const std::shared_ptr<ast::Node> & node);
            void show();

        private:
            void compile_integer(const std::shared_ptr<ast::Node> & node);
            void compile_program(const std::shared_ptr<ast::Node> & node);
            void compile_infix(const std::shared_ptr<ast::Node> & node);
            void compile_expression_statement(const std::shared_ptr<ast::Node> & node);
            void compile_float(const std::shared_ptr<ast::Node> & node);
            void compile_prefix(const std::shared_ptr<ast::Node> & node);
            void compile_bool(const std::shared_ptr<ast::Node> & node);
            void compile_null(const std::shared_ptr<ast::Node> & node);
            void compile_string(const std::shared_ptr<ast::Node> & node);
            void compile_identifier(const std::shared_ptr<ast::Node> & node);
            void compile_assign(const std::shared_ptr<ast::Node> & node);
            void compile_assign_identifier(const std::shared_ptr<ast::Node> & node);
            void compile_assign_index(const std::shared_ptr<ast::Node> & node);
            void compile_assign_property(const std::shared_ptr<ast::Node> & node);
            void compile_compound(const std::shared_ptr<ast::Node> & node);
            void compile_postfix(const std::shared_ptr<ast::Node> & node);
            void compile_ternary(const std::shared_ptr<ast::Node> & node);
            void compile_block(const std::shared_ptr<ast::Node> & node);
            void compile_if(const std::shared_ptr<ast::Node> & node);
            void compile_while(const std::shared_ptr<ast::Node> & node);
            void compile_for(const std::shared_ptr<ast::Node> & node);
            void compile_foreach(const std::shared_ptr<ast::Node> & node);
            void compile_switch(const std::shared_ptr<ast::Node> & node);
            void compile_list(const std::shared_ptr<ast::Node> & node);
            void compile_hash(const std::shared_ptr<ast::Node> & node);
            void compile_index(const std::shared_ptr<ast::Node> & node);
            void compile_property(const std::shared_ptr<ast::Node> & node);
            void compile_in(const std::shared_ptr<ast::Node> & node);
            void compile_function(const std::shared_ptr<ast::Node> & node);
            void compile_return(const std::shared_ptr<ast::Node> & node);
            void compile_call(const std::shared_ptr<ast::Node> & node);
            void compile_method(const std::shared_ptr<ast::Node> & node);

            int emit(Code::Opcode op, const std::vector<int> & operands = {});
            int add_constant(const std::shared_ptr<Object> & obj);

            void load(const std::shared_ptr<Symbol> & symbol);
            void save(const std::shared_ptr<Symbol> & symbol);

            void change_operand(int pos, int operand);

            void enter_layer();
            void leave_layer(int break_pos, int continue_pos);

            void enter_scope();
            std::shared_ptr<Scope> leave_scope();

        public:
            std::vector<std::shared_ptr<Object>> m_constants;
            std::shared_ptr<SymbolTable> m_symbol_table;
            std::shared_ptr<Layer> m_layer;
            std::shared_ptr<Scope> m_scope;
        };
    }
}