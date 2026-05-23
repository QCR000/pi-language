#include <evaluator/evaluator.h>
#include <object/class_object.h>
#include <ast/class_node.h>
using namespace pi::evaluator;

std::shared_ptr<Object> Evaluator::eval_class(const std::shared_ptr<ast::ClassNode> & node, Environment * env)
{
    auto cls = std::make_shared<object::Class>();
    cls->m_name = node->m_name->m_value;

    // 解析父类
    if (node->m_base_class)
    {
        auto base = env->get(node->m_base_class->m_value);
        if (base && base->type() == Object::OBJECT_CLASS)
        {
            cls->m_base_class = std::dynamic_pointer_cast<object::Class>(base);
        }
    }

    // 解析方法
    for (auto & method_pair : node->m_methods)
    {
        cls->m_methods[method_pair.first] = method_pair.second;
    }

    // 将类存入环境
    env->set(cls->m_name, cls);

    return cls;
}

std::shared_ptr<Object> Evaluator::apply_class_method(const std::shared_ptr<object::Instance> & instance, const std::string & method_name, const std::vector<std::shared_ptr<Object>> & args, Environment * env)
{
    // 在实例类中查找方法
    auto method_it = instance->m_class->m_methods.find(method_name);
    std::shared_ptr<ast::Function> fn;

    if (method_it != instance->m_class->m_methods.end())
    {
        fn = method_it->second;
    }
    else if (instance->m_class->m_base_class)
    {
        // 在父类中查找方法
        auto base_method_it = instance->m_class->m_base_class->m_methods.find(method_name);
        if (base_method_it != instance->m_class->m_base_class->m_methods.end())
        {
            fn = base_method_it->second;
        }
    }

    if (!fn)
    {
        return new_error("method not found: %s", method_name.c_str());
    }

    // 创建方法调用的环境
    auto fn_env = new Environment(env ? env : nullptr);
    fn_env->set("self", instance);

    // 设置参数（跳过 self 参数）
    size_t param_idx = 0;
    for (size_t i = 0; i < fn->m_parameters.size(); ++i)
    {
        if (fn->m_parameters[i]->m_value == "self")
        {
            // 设置 self 参数
            fn_env->set("self", instance);
            continue;
        }
        if (param_idx < args.size())
        {
            fn_env->set(fn->m_parameters[i]->m_value, args[param_idx++]);
        }
        else
        {
            // 检查是否有默认值
            auto default_it = fn->m_defaults.find(fn->m_parameters[i]->m_value);
            if (default_it != fn->m_defaults.end())
            {
                fn_env->set(fn->m_parameters[i]->m_value, eval(default_it->second, fn_env));
            }
        }
    }

    // 执行函数体
    std::shared_ptr<Object> result = Object::new_null();
    for (auto & stmt : fn->m_body->m_statements)
    {
        result = eval(stmt, fn_env);
        if (result->type() == Object::OBJECT_RETURN)
        {
            auto ret = std::dynamic_pointer_cast<object::Return>(result);
            result = ret->m_value;
            break;
        }
        if (result->type() == Object::OBJECT_ERROR)
        {
            break;
        }
    }

    delete fn_env;
    return result;
}