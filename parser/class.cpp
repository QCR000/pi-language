#include <parser/parser.h>
#include <ast/expression_statement.h>
using namespace pi::parser;

std::shared_ptr<Expression> Parser::parse_class()
{
    std::shared_ptr<ClassNode> e(new ClassNode());
    e->m_token = m_curr;

    // Expect class name
    if (!expect_peek_token(Token::TOKEN_IDENTIFIER))
    {
        return nullptr;
    }
    std::shared_ptr<Identifier> name(new Identifier());
    name->m_token = m_curr;
    name->m_value = m_curr.literal();
    e->m_name = name;

    // Optional inheritance: class Name(BaseClass)
    if (peek_token_is(Token::TOKEN_LPAREN))
    {
        next_token(); // consume (
        next_token(); // consume base class name
        std::shared_ptr<Identifier> base_class(new Identifier());
        base_class->m_token = m_curr;
        base_class->m_value = m_curr.literal();
        e->m_base_class = base_class;
        next_token(); // consume )
    }

    // Expect colon or left brace
    if (peek_token_is(Token::TOKEN_COLON))
    {
        next_token(); // consume colon
    }
    else if (!expect_peek_token(Token::TOKEN_LBRACE))
    {
        return nullptr;
    }

    // Skip opening brace if present
    if (peek_token_is(Token::TOKEN_LBRACE))
    {
        next_token();
    }

    // Parse class body
    e->m_body = std::make_shared<Block>();
    e->m_methods.clear();

    while (m_curr.type() != Token::TOKEN_RBRACE && m_curr.type() != Token::TOKEN_EOF)
    {
        if (curr_token_is(Token::TOKEN_DEF))
        {
            next_token(); // consume 'def', move to method name
            std::shared_ptr<Expression> method_expr = parse_function();
            if (method_expr)
            {
                auto fn = std::dynamic_pointer_cast<Function>(method_expr);
                if (fn)
                {
                    // Add self parameter if not present
                    if (fn->m_parameters.empty() || fn->m_parameters[0]->m_value != "self")
                    {
                        std::shared_ptr<Identifier> self_param(new Identifier());
                        self_param->m_token = fn->m_token;
                        self_param->m_value = "self";
                        fn->m_parameters.insert(fn->m_parameters.begin(), self_param);
                    }
                    // Store method
                    if (!fn->m_name.empty())
                    {
                        e->m_methods[fn->m_name] = fn;
                    }
                    // Add to body
                    std::shared_ptr<ExpressionStatement> stmt(new ExpressionStatement());
                    stmt->m_expression = fn;
                    e->m_body->m_statements.push_back(stmt);
                }
            }
        }
        else if (curr_token_is(Token::TOKEN_SEMICOLON) || curr_token_is(Token::TOKEN_COLON))
        {
            // Skip empty statements
        }
        else
        {
            // Try to parse other statements
            std::shared_ptr<Statement> stmt = parse_statement();
            if (stmt)
            {
                e->m_body->m_statements.push_back(stmt);
            }
        }

        // Advance to next token if not at end
        if (m_curr.type() != Token::TOKEN_EOF && m_curr.type() != Token::TOKEN_RBRACE)
        {
            next_token();
        }
    }

    // Consume closing brace
    if (m_curr.type() == Token::TOKEN_RBRACE)
    {
        next_token();
    }

    return e;
}

std::shared_ptr<Block> Parser::parse_class_body()
{
    return std::make_shared<Block>();
}