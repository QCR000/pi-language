#include <parser/parser.h>
using namespace pi::parser;

std::shared_ptr<Statement> Parser::parse_statement()
{
    switch (m_curr.type())
    {
        case Token::TOKEN_BREAK:
            return parse_break();
        case Token::TOKEN_CONTINUE:
            return parse_continue();
        case Token::TOKEN_RETURN:
            return parse_return();
        case Token::TOKEN_LET:
            return parse_let();
        case Token::TOKEN_TRY:
            return parse_try();
        case Token::TOKEN_DEF:
        {
            std::shared_ptr<ExpressionStatement> stmt(new ExpressionStatement());
            stmt->m_expression = parse_function();
            return stmt;
        }
        case Token::TOKEN_CLASS:
        {
            // 类声明作为语句处理
            std::shared_ptr<ExpressionStatement> stmt(new ExpressionStatement());
            stmt->m_expression = parse_class();
            return stmt;
        }
        case Token::TOKEN_IMPORT:
        {
            std::shared_ptr<ExpressionStatement> stmt(new ExpressionStatement());
            stmt->m_expression = parse_import();
            return stmt;
        }
        default:
            return parse_expression_statement();
    }
}

std::shared_ptr<ExpressionStatement> Parser::parse_expression_statement()
{
    std::shared_ptr<ExpressionStatement> s(new ExpressionStatement());
    s->m_token = m_curr;
    s->m_expression = parse_expression(LOWEST);
    while (peek_token_is(Token::TOKEN_SEMICOLON))
    {
        next_token();
    }
    return s;
}