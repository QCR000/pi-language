#pragma once

#include <token/token.h>
using namespace pi::token;

#include <lexer/lexer.h>
using namespace pi::lexer;

#include <ast/header.h>
using namespace pi::ast;

namespace pi
{
    namespace parser
    {
        class Parser
        {
        public:
            enum Precedence
            {
                LOWEST = 0,
                ASSIGN,     // =, +=, -=, *=, /=, %=, &=, |=, ^=, <<=, >>=
                IN,         // in
                LOGIC,      // &, |, ^, &&, ||, <<, >>
                TERNARY,    // ?
                COMPARE,    // >, >=, <, <=, ==, !=
                SUM,        // +, -
                PRODUCT,    // *, /
                PREFIX,     // -a, ~a, !a
                CALL,       // function(x)
                INDEX,      // list[index]
                DOT,        // object.property or object.function()
            };

            Parser();
            Parser(const std::shared_ptr<Lexer> & lexer);
            ~Parser();

            // 前缀表达式构建函数原型定义
            typedef std::shared_ptr<Expression> (Parser::*prefix_parse_fn)(void);

            // 中缀表达式构建函数原型定义
            typedef std::shared_ptr<Expression> (Parser::*infix_parse_fn)(const std::shared_ptr<Expression> &);

            // 后缀表达式构建函数原型定义
            typedef std::shared_ptr<Expression> (Parser::*postfix_parse_fn)(const std::shared_ptr<Expression> &);

            std::list<string> & errors();
            void peek_error(Token::Type type);
            void next_token();
            bool curr_token_is(Token::Type type);
            bool peek_token_is(Token::Type type);
            bool expect_peek_token(Token::Type type);

            int curr_token_precedence();
            int peek_token_precedence();

            void no_prefix_parse_fn_error(Token::Type type);

            std::shared_ptr<Expression> parse_expression(int precedence);
            std::vector<std::shared_ptr<Expression>> parse_expression_list(Token::Type end);

            std::shared_ptr<ExpressionStatement> parse_expression_statement();
            std::shared_ptr<Statement> parse_statement();
            std::shared_ptr<Program> parse_program();
            std::shared_ptr<Block> parse_block();
            std::shared_ptr<Break> parse_break();
            std::shared_ptr<Continue> parse_continue();
            std::shared_ptr<Return> parse_return();

            // prefix
            std::shared_ptr<Expression> parse_integer();
            std::shared_ptr<Expression> parse_float();
            std::shared_ptr<Expression> parse_bool();
            std::shared_ptr<Expression> parse_group();
            std::shared_ptr<Expression> parse_prefix();
            std::shared_ptr<Expression> parse_string();
            std::shared_ptr<Expression> parse_null();
            std::shared_ptr<Expression> parse_identifier();
            std::shared_ptr<Expression> parse_if();
            std::shared_ptr<Expression> parse_while();
            std::shared_ptr<Expression> parse_for();
            std::shared_ptr<Expression> parse_foreach(const Token & token);
            std::shared_ptr<Expression> parse_switch();
            std::shared_ptr<Expression> parse_list();
            std::shared_ptr<Expression> parse_hash();
            std::shared_ptr<Expression> parse_function();
            bool parse_function_parameters(const std::shared_ptr<Function> & fn);

            // infix
            std::shared_ptr<Expression> parse_infix(const std::shared_ptr<Expression> & left);
            std::shared_ptr<Expression> parse_assign(const std::shared_ptr<Expression> & left);
            std::shared_ptr<Expression> parse_compound(const std::shared_ptr<Expression> & left);
            std::shared_ptr<Expression> parse_ternary(const std::shared_ptr<Expression> & left);
            std::shared_ptr<Expression> parse_index(const std::shared_ptr<Expression> & left);
            std::shared_ptr<Expression> parse_dot(const std::shared_ptr<Expression> & left);
            std::shared_ptr<Expression> parse_in(const std::shared_ptr<Expression> & left);
            std::shared_ptr<Expression> parse_call(const std::shared_ptr<Expression> & left);

            // postfix
            std::shared_ptr<Expression> parse_postfix(const std::shared_ptr<Expression> & left);

            // class
            std::shared_ptr<Expression> parse_class();
            std::shared_ptr<Block> parse_class_body();
            std::shared_ptr<Statement> parse_let();
            std::shared_ptr<Statement> parse_try();
            std::shared_ptr<Expression> parse_throw();
            std::shared_ptr<Expression> parse_import();

        private:
            std::shared_ptr<Lexer> m_lexer;
            std::list<string> m_errors;
            Token m_curr;
            Token m_peek;
            static std::map<Token::Type, prefix_parse_fn> m_prefix_parse_fns;
            static std::map<Token::Type, infix_parse_fn> m_infix_parse_fns;
            static std::map<Token::Type, postfix_parse_fn> m_postfix_parse_fns;
            static std::map<Token::Type, int> m_precedences;
        };
    }
}
