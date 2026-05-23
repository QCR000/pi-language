#include <evaluator/evaluator.h>
using namespace pi::evaluator;

std::shared_ptr<Object> Evaluator::eval_for(const std::shared_ptr<ast::For> & node, Environment * env)
{
    // Eval the starter (x = 0)
    auto starter = eval(node->m_starter, env);
    if (is_error(starter))
    {
        return starter;
    }
    while (true)
    {
        // Evaluate the for condition
        auto condition = eval(node->m_condition, env);
        if ((is_error(condition)))
        {
            return condition;
        }
        if (!is_true(condition))
        {
            break;
        }
        // If truthy, execute the block and the closer
        auto obj = eval(node->m_body, env);
        if (is_error(obj))
        {
            return obj;
        }
        if (obj->type() == Object::OBJECT_BREAK)
        {
            break;
        }
        else if ( obj->type() == Object::OBJECT_RETURN)
        {
            return obj;
        }
        auto closer = eval(node->m_closer, env);
        if (is_error(closer))
        {
            return closer;
        }
    }
    return new_null();
}