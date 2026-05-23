#include <parser/parser.h>
using namespace pi::parser;

std::shared_ptr<Expression> Parser::parse_while()
{
    std::shared_ptr<While> e(new While());
    e->m_token = m_curr;
    next_token();
    e->m_condition = parse_expression(LOWEST);
    if (!expect_peek_token(Token::TOKEN_LBRACE))
    {
        return nullptr;
    }
    e->m_body = parse_block();
    return e;
}
