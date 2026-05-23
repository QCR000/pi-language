#include <evaluator/evaluator.h>
using namespace pi::evaluator;

std::shared_ptr<Object> Evaluator::eval_postfix(const std::shared_ptr<ast::Postfix> & node, Environment * env)
{
    auto left = eval(node->m_left, env);
    if (is_error(left))
    {
        return left;
    }
    std::shared_ptr<Object> val;
    if (left->type() == Object::OBJECT_INTEGER)
    {
        auto i = std::dynamic_pointer_cast<object::Integer>(left);
        if (node->m_operator == "++")
        {
            val = new_integer(i->m_value + 1);
        }
        else if (node->m_operator == "--")
        {
            val = new_integer(i->m_value - 1);
        }
        else
        {
            return new_error("postfix operator not support: %s", node->m_operator.c_str());
        }
    }
    else if (left->type() == Object::OBJECT_FLOAT)
    {
        auto f = std::dynamic_pointer_cast<object::Float>(left);
        if (node->m_operator == "++")
        {
            val = new_float(f->m_value + 1);
        }
        else if (node->m_operator == "--")
        {
            val = new_float(f->m_value - 1);
        }
        else
        {
            return new_error("postfix operator not support: %s", node->m_operator.c_str());
        }
    }
    else
    {
        return new_error("postfix not support: %s%s", left->name().c_str(), node->m_operator.c_str());
    }
    switch (node->m_left->type())
    {
        case Node::NODE_IDENTIFIER:
        {
            auto expr = std::dynamic_pointer_cast<ast::Identifier>(node->m_left);
            env->set(expr->m_value, val);
            break;
        }
        case Node::NODE_INDEX:
        {
            auto expr = std::dynamic_pointer_cast<ast::Index>(node->m_left);
            return eval_index_assignment(expr, val, env);
        }
        case Node::NODE_PROPERTY:
        {
            auto expr = std::dynamic_pointer_cast<ast::Property>(node->m_left);
            return eval_property_assignment(expr, val, env);
        }
        default:
            break;
    }
    return new_null();
}
