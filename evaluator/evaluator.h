#pragma once

#include <stdexcept>

#include <ast/header.h>
using namespace pi;
using namespace pi::ast;

#include <object/header.h>
using namespace pi::object;

#include <evaluator/environment.h>

namespace pi
{
    namespace evaluator
    {
        class Evaluator
        {
        public:
            Evaluator() {}
            ~Evaluator() {}

            bool is_error(const std::shared_ptr<Object> & obj);
            bool is_true(const std::shared_ptr<Object> & obj);

            std::shared_ptr<Object> new_error(const char * format, ...);
            std::shared_ptr<Object> new_integer(int64_t value);
            std::shared_ptr<Object> new_float(double value);
            std::shared_ptr<Object> new_bool(bool value);
            std::shared_ptr<Object> new_string(const string & value);
            std::shared_ptr<Object> new_null();
            std::shared_ptr<Object> new_break();
            std::shared_ptr<Object> new_continue();

            std::shared_ptr<Object> cast_from_integer_to_float(const std::shared_ptr<Object> & obj);

            std::shared_ptr<Object> eval(const std::shared_ptr<ast::Node> & node, Environment * env);
            std::shared_ptr<Object> eval_program(const std::list<std::shared_ptr<ast::Statement>> & stmts, Environment * env);
            std::shared_ptr<Object> eval_integer(const std::shared_ptr<ast::Integer> & node);
            std::shared_ptr<Object> eval_float(const std::shared_ptr<ast::Float> & node);
            std::shared_ptr<Object> eval_bool(const std::shared_ptr<ast::Bool> & node);
            std::shared_ptr<Object> eval_string(const std::shared_ptr<ast::String> & node);
            std::shared_ptr<Object> eval_null(const std::shared_ptr<ast::Null> & node);
            std::shared_ptr<Object> eval_identifier(const std::shared_ptr<ast::Identifier> & node, Environment * env);
            std::shared_ptr<Object> eval_assign(const std::shared_ptr<ast::Assign> & node, Environment * env);
            std::shared_ptr<Object> eval_compound(const std::shared_ptr<ast::Compound> & node, Environment * env);
            std::shared_ptr<Object> eval_ternary(const std::shared_ptr<ast::Ternary> & node, Environment * env);
            std::shared_ptr<Object> eval_block(const std::shared_ptr<ast::Block> & node, Environment * env);
            std::shared_ptr<Object> eval_if(const std::shared_ptr<ast::If> & node, Environment * env);
            std::shared_ptr<Object> eval_break(const std::shared_ptr<ast::Break> & node);
            std::shared_ptr<Object> eval_continue(const std::shared_ptr<ast::Continue> & node);
            std::shared_ptr<Object> eval_while(const std::shared_ptr<ast::While> & node, Environment * env);
            std::shared_ptr<Object> eval_for(const std::shared_ptr<ast::For> & node, Environment * env);
            std::shared_ptr<Object> eval_foreach(const std::shared_ptr<ast::Foreach> & node, Environment * env);
            std::shared_ptr<Object> eval_switch(const std::shared_ptr<ast::Switch> & node, Environment * env);
            std::shared_ptr<Object> eval_list(const std::shared_ptr<ast::List> & node, Environment * env);
            std::shared_ptr<Object> eval_hash(const std::shared_ptr<ast::Hash> & node, Environment * env);
            std::shared_ptr<Object> eval_function(const std::shared_ptr<ast::Function> & node, Environment * env);
            std::shared_ptr<Object> eval_return(const std::shared_ptr<ast::Return> & node, Environment * env);

            // class
            std::shared_ptr<Object> eval_class(const std::shared_ptr<ast::ClassNode> & node, Environment * env);
            std::shared_ptr<Object> apply_class_method(const std::shared_ptr<object::Instance> & instance, const std::string & method_name, const std::vector<std::shared_ptr<Object>> & args, Environment * env);

            // try-catch
            std::shared_ptr<Object> m_error;  // 当前捕获的异常
            std::shared_ptr<Object> eval_try(const std::shared_ptr<ast::TryNode> & node, Environment * env);

            // call
            std::shared_ptr<Object> eval_call(const std::shared_ptr<ast::Call> & node, Environment * env);
            std::shared_ptr<Object> apply_function(const std::shared_ptr<Object> & fn, const std::vector<std::shared_ptr<Object>> & args, Environment * env);
            Environment * extend_function_env(const std::shared_ptr<object::Function> & fn, const std::vector<std::shared_ptr<Object>> & args);

            // method
            std::shared_ptr<Object> eval_method(const std::shared_ptr<ast::Method> & node, Environment * env);
            std::shared_ptr<Object> apply_method(const std::shared_ptr<Object> & obj, const std::shared_ptr<ast::Expression> & method, const std::vector<std::shared_ptr<Object>> & args);

            // index
            std::shared_ptr<Object> eval_index_expression(const std::shared_ptr<ast::Index> & node, Environment * env);
            std::shared_ptr<Object> eval_string_index_expression(const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & index);
            std::shared_ptr<Object> eval_list_index_expression(const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & index);
            std::shared_ptr<Object> eval_hash_index_expression(const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & index);

            // index assign
            std::shared_ptr<Object> eval_index_assignment(const std::shared_ptr<ast::Index> & name, const std::shared_ptr<Object> & val, Environment * env);
            std::shared_ptr<Object> eval_list_index_assignment(const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & index, const std::shared_ptr<Object> & val);
            std::shared_ptr<Object> eval_hash_index_assignment(const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & index, const std::shared_ptr<Object> & val);

            // property
            std::shared_ptr<Object> eval_property_expression(const std::shared_ptr<ast::Property> & node, Environment * env);

            // property assign
            std::shared_ptr<Object> eval_property_assignment(const std::shared_ptr<ast::Property> & name, const std::shared_ptr<Object> & val, Environment * env);

            // in
            std::shared_ptr<Object> eval_in(const std::shared_ptr<ast::In> & node, Environment * env);
            std::shared_ptr<Object> eval_in_string(const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);
            std::shared_ptr<Object> eval_in_list(const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);
            std::shared_ptr<Object> eval_in_hash(const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);

            // prefix
            std::shared_ptr<Object> eval_prefix(const std::shared_ptr<ast::Prefix> & node, Environment * env);
            std::shared_ptr<Object> eval_minus_prefix_operator_expression(const std::shared_ptr<Object> & right);
            std::shared_ptr<Object> eval_tilde_prefix_operator_expression(const std::shared_ptr<Object> & right);
            std::shared_ptr<Object> eval_bang_operator_expression(const std::shared_ptr<Object> & right);

            // infix
            std::shared_ptr<Object> eval_infix(const string & op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);
            std::shared_ptr<Object> eval_integer_infix_expression(const string & op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);
            std::shared_ptr<Object> eval_float_infix_expression(const string & op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);
            std::shared_ptr<Object> eval_bool_infix_expression(const string & op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);
            std::shared_ptr<Object> eval_string_infix_expression(const string & op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);
            std::shared_ptr<Object> eval_string_integer_infix_expression(const string & op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);
            std::shared_ptr<Object> eval_null_infix_expression(const string & op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);
            std::shared_ptr<Object> eval_list_infix_expression(const string & op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);
            std::shared_ptr<Object> eval_list_integer_infix_expression(const string & op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);
            std::shared_ptr<Object> eval_diff_type_infix_expression(const string & op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);

            // postfix
            std::shared_ptr<Object> eval_postfix(const std::shared_ptr<ast::Postfix> & node, Environment * env);

            // import
            std::shared_ptr<Object> eval_import(const std::shared_ptr<ast::ImportNode> & node, Environment * env);
        };
    }
}