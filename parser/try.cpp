#include <parser/parser.h>
#include <ast/try_node.h>
using namespace pi::parser;

std::shared_ptr<Statement> Parser::parse_try()
{
    auto try_node = std::make_shared<TryNode>();
    try_node->m_token = m_curr;

    // 期望 try 后跟左花括号
    if (!expect_peek_token(Token::TOKEN_LBRACE))
    {
        return nullptr;
    }

    // 解析 try 块
    try_node->m_try_block = parse_block();

    // 解析 catch 块
    while (peek_token_is(Token::TOKEN_CATCH))
    {
        next_token(); // 消费 catch
        if (!expect_peek_token(Token::TOKEN_LBRACE))
        {
            return nullptr;
        }
        try_node->m_catch_blocks.push_back(parse_block());
    }

    // 解析 finally 块（可选）
    if (peek_token_is(Token::TOKEN_FINALLY))
    {
        next_token(); // 消费 finally
        if (!expect_peek_token(Token::TOKEN_LBRACE))
        {
            return nullptr;
        }
        try_node->m_finally_block = parse_block();
    }

    return try_node;
}