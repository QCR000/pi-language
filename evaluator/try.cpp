#include <evaluator/evaluator.h>
#include <ast/try_node.h>
#include <ast/throw_node.h>
using namespace pi::evaluator;

std::shared_ptr<Object> Evaluator::eval_try(const std::shared_ptr<ast::TryNode> & node, Environment * env)
{
    std::shared_ptr<Object> result;

    // 执行 try 块 - 错误通过返回 OBJECT_ERROR 来表示
    result = eval(node->m_try_block, env);

    // 如果 try 块产生了错误，执行 catch 块
    bool has_error = is_error(result);
    if (has_error)
    {
        // 清除错误状态，以便 catch 块可以正常执行
        m_error.reset();

        if (!node->m_catch_blocks.empty())
        {
            auto catch_env = new Environment(env);
            for (auto & catch_block : node->m_catch_blocks)
            {
                auto catch_result = eval(catch_block, catch_env);
                if (!is_error(catch_result))
                {
                    result = catch_result;
                    break;
                }
            }
            delete catch_env;
        }
        else
        {
            // 没有 catch 块，错误向上传播
            return result;
        }
    }

    // 执行 finally 块（如果有）
    if (node->m_finally_block)
    {
        auto finally_result = eval(node->m_finally_block, env);
        // finally 块的错误优先
        if (is_error(finally_result))
        {
            return finally_result;
        }
    }

    return result;
}