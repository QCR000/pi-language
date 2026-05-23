#include <parser/parser.h>
using namespace pi::parser;

std::shared_ptr<Expression> Parser::parse_function()
{
    std::shared_ptr<Function> e(new Function());
    e->m_token = m_curr;

    // 如果当前是 def 或 function 关键字，需要获取函数名
    if (curr_token_is(Token::TOKEN_DEF) || curr_token_is(Token::TOKEN_FUNCTION))
    {
        // m_peek 应该是函数名
        if (!expect_peek_token(Token::TOKEN_IDENTIFIER))
        {
            return nullptr;
        }
        e->m_name = m_curr.literal();
    }
    else
    {
        // 直接是函数表达式：已经知道函数名
        e->m_name = m_curr.literal();
    }

    // 消费左括号
    if (!expect_peek_token(Token::TOKEN_LPAREN))
    {
        return nullptr;
    }

    // 检查是否是冒号语法的模式: `(params):`
    // 在调用 parse_function_parameters 之前检查 m_peek
    bool is_colon_syntax = peek_token_is(Token::TOKEN_COLON);

    // 解析参数
    if (!parse_function_parameters(e))
    {
        return nullptr;
    }

    // 函数体可能在同一行 `def foo() { ... }` 或下一行
    if (peek_token_is(Token::TOKEN_LBRACE))
    {
        next_token(); // 消费 {
        e->m_body = parse_block();
    }
    else if (is_colon_syntax)
    {
        // 冒号语法：多行缩进函数体
        next_token(); // 消费 :
        if (peek_token_is(Token::TOKEN_LBRACE))
        {
            next_token(); // 消费 {
            e->m_body = parse_block();
        }
        else
        {
            // 解析缩进函数体
            e->m_body = std::make_shared<Block>();
            while (!peek_token_is(Token::TOKEN_CLASS) && !peek_token_is(Token::TOKEN_EOF) && !peek_token_is(Token::TOKEN_DEF))
            {
                auto stmt = parse_statement();
                if (stmt)
                {
                    e->m_body->m_statements.push_back(stmt);
                }
                next_token(); // 消费语句结束 token
            }
        }
    }
    else
    {
        // 单行函数体
        e->m_body = std::make_shared<Block>();
    }

    return e;
}

bool Parser::parse_function_parameters(const std::shared_ptr<Function> & fn)
{
    // 如果下一个 token 是 )，说明没有参数
    if (peek_token_is(Token::TOKEN_RPAREN))
    {
        next_token(); // 消费 )
        return true;
    }

    // 消费左括号
    next_token();

    // 处理第一个参数
    std::shared_ptr<Identifier> ident(new Identifier());
    ident->m_token = m_curr;
    ident->m_value = m_curr.literal();
    fn->m_parameters.push_back(ident);

    // 处理默认参数
    if (peek_token_is(Token::TOKEN_ASSIGN))
    {
        next_token();
        next_token();
        fn->m_defaults[ident->m_value] = parse_expression(LOWEST);
    }

    // 处理剩余参数
    while (peek_token_is(Token::TOKEN_COMMA))
    {
        next_token(); // 消费逗号
        next_token(); // 移到参数名
        std::shared_ptr<Identifier> ident(new Identifier());
        ident->m_token = m_curr;
        ident->m_value = m_curr.literal();
        fn->m_parameters.push_back(ident);

        // 处理默认参数
        if (peek_token_is(Token::TOKEN_ASSIGN))
        {
            next_token();
            next_token();
            fn->m_defaults[ident->m_value] = parse_expression(LOWEST);
        }
    }

    // 检查右括号
    if (!expect_peek_token(Token::TOKEN_RPAREN))
    {
        return false;
    }

    return true;
}