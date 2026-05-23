#include <parser/parser.h>
#include <ast/throw_node.h>
using namespace pi::parser;

std::shared_ptr<Expression> Parser::parse_throw()
{
    auto throw_node = std::make_shared<ThrowNode>();
    throw_node->m_token = m_curr;

    next_token(); // 消费 throw 关键字

    // 解析异常表达式
    throw_node->m_expression = parse_expression(LOWEST);

    // 如果没有解析到表达式，报告错误
    if (!throw_node->m_expression)
    {
        return nullptr;
    }

    return throw_node;
}