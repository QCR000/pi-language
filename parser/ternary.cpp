#include <parser/parser.h>
using namespace pi::parser;

std::shared_ptr<Expression> Parser::parse_ternary(const std::shared_ptr<Expression> & left)
{
    std::shared_ptr<Ternary> e(new Ternary());
    e->m_token = m_curr;
    e->m_condition = left;
    next_token(); // skip the '?'
    int precedence = curr_token_precedence();
    e->m_if_true = parse_expression(precedence);
    if (!expect_peek_token(Token::TOKEN_COLON))
    {
        return nullptr;
    }
    next_token();
    e->m_if_false = parse_expression(precedence);
    return e;
}
