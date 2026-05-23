#include <parser/parser.h>
using namespace pi::parser;

std::shared_ptr<Expression> Parser::parse_call(const std::shared_ptr<Expression> & left)
{
    std::shared_ptr<Call> e(new Call());
    e->m_token = m_curr;
    e->m_function = left;

    // Consume the opening '('
    next_token();

    // Collect positional and keyword arguments separately
    // First, collect positional arguments using parse_expression_list
    e->m_arguments = parse_expression_list(Token::TOKEN_RPAREN);

    // Now check if there are keyword arguments
    // Note: after parse_expression_list, the closing paren has been consumed
    // We need to re-check for kwargs - but standard call syntax doesn't allow this
    // The kwargs are handled inline during argument parsing

    return e;
}