#include <parser/parser.h>
using namespace pi::parser;

std::shared_ptr<Expression> Parser::parse_expression(int precedence)
{
    auto prefix = m_prefix_parse_fns.find(m_curr.type());
    if (prefix == m_prefix_parse_fns.end())
    {
        no_prefix_parse_fn_error(m_curr.type());
        return nullptr;
    }
    std::shared_ptr<Expression> e = (this->*(prefix->second))();
    while (!peek_token_is(Token::TOKEN_SEMICOLON) && precedence < peek_token_precedence())
    {
        auto infix = m_infix_parse_fns.find(m_peek.type());
        if (infix == m_infix_parse_fns.end())
        {
            return e;
        }
        next_token();
        e = (this->*(infix->second))(e);
    }
    auto postfix = m_postfix_parse_fns.find(m_peek.type());
    if (postfix == m_postfix_parse_fns.end())
    {
        return e;
    }
    next_token();
    e = (this->*(postfix->second))(e);
    return e;
}

std::vector<std::shared_ptr<Expression>> Parser::parse_expression_list(Token::Type end)
{
    std::vector<std::shared_ptr<Expression>> expr_list;
    if (peek_token_is(end))
    {
        next_token();
        return expr_list;
    }
    // Don't consume '(' here - it should already be consumed by the caller (parse_call)
    // Just parse the first expression
    expr_list.push_back(parse_expression(LOWEST));

    // Handle commas: check if current token is comma, consume it,
    // then parse_expression will consume the next token as the new expression
    while (curr_token_is(Token::TOKEN_COMMA))
    {
        next_token(); // consume ',' only
        expr_list.push_back(parse_expression(LOWEST));
    }

    if (!expect_peek_token(end))
    {
        return std::vector<std::shared_ptr<Expression>>();
    }
    return expr_list;
}