#include <parser/parser.h>
#include <ast/import_node.h>

using namespace pi::parser;

std::shared_ptr<Expression> Parser::parse_import()
{
    std::shared_ptr<ImportNode> node(new ImportNode());
    node->m_token = m_curr;

    // 跳过 import 关键字
    next_token();

    // 解析模块名 (标识符或字符串)
    if (curr_token_is(Token::TOKEN_IDENTIFIER))
    {
        node->m_module_name = m_curr.literal();

        // 检查是否有 from 关键字
        if (peek_token_is(Token::TOKEN_FROM))
        {
            next_token(); // 跳过 from
            next_token(); // 跳过模块名

            // 解析 imports 部分 (from xxx import {a, b, c})
            if (curr_token_is(Token::TOKEN_LBRACE))
            {
                next_token(); // 跳过 {

                while (!curr_token_is(Token::TOKEN_RBRACE) && !curr_token_is(Token::TOKEN_EOF))
                {
                    if (curr_token_is(Token::TOKEN_IDENTIFIER))
                    {
                        node->m_imports.push_back(m_curr.literal());
                    }
                    next_token();
                    if (peek_token_is(Token::TOKEN_COMMA))
                    {
                        next_token(); // 跳过逗号
                        next_token();
                    }
                }
                if (curr_token_is(Token::TOKEN_RBRACE))
                {
                    next_token(); // 跳过 }
                }
            }

            // 检查是否有 as 关键字
            if (peek_token_is(Token::TOKEN_AS))
            {
                next_token(); // 跳过 as
                next_token(); // 跳过别名
                if (curr_token_is(Token::TOKEN_IDENTIFIER))
                {
                    node->m_alias = m_curr.literal();
                }
            }
        }
    }
    else if (curr_token_is(Token::TOKEN_STRING))
    {
        node->m_module_name = m_curr.literal();
        // 去掉引号
        if (node->m_module_name.length() >= 2)
        {
            node->m_module_name = node->m_module_name.substr(1, node->m_module_name.length() - 2);
        }
    }

    // 跳过分号
    while (peek_token_is(Token::TOKEN_SEMICOLON))
    {
        next_token();
    }

    return node;
}