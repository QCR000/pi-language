#include <parser/parser.h>
#include <ast/assign.h>
using namespace pi::parser;

std::shared_ptr<Statement> Parser::parse_let()
{
    // 消费 let 关键字
    next_token();

    // 当前 token 应该是变量名
    if (!curr_token_is(Token::TOKEN_IDENTIFIER))
    {
        peek_error(Token::TOKEN_IDENTIFIER);
        return nullptr;
    }

    auto ident = std::make_shared<Identifier>();
    ident->m_token = m_curr;
    ident->m_value = m_curr.literal();

    next_token(); // 移动到 =

    // 检查是否是 =
    if (!curr_token_is(Token::TOKEN_ASSIGN))
    {
        peek_error(Token::TOKEN_ASSIGN);
        return nullptr;
    }

    next_token(); // 移动到表达式

    // 解析表达式
    auto expr = parse_expression(LOWEST);

    // 消费分号
    while (peek_token_is(Token::TOKEN_SEMICOLON))
    {
        next_token();
    }

    // 将标识符和表达式包装为赋值
    auto assign = std::make_shared<Assign>();
    assign->m_token = ident->m_token;
    assign->m_name = ident;
    assign->m_value = expr;

    auto stmt = std::make_shared<ExpressionStatement>();
    stmt->m_token = ident->m_token;
    stmt->m_expression = assign;
    return stmt;
}