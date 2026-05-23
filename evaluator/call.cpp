#include <evaluator/evaluator.h>
using namespace pi::evaluator;

std::shared_ptr<Object> Evaluator::eval_call(const std::shared_ptr<ast::Call> & node, Environment * env)
{
    auto obj = eval(node->m_function, env);
    if (is_error(obj))
    {
        return obj;
    }
    std::vector<std::shared_ptr<Object>> args;
    switch (obj->type())
    {
        case Object::OBJECT_FUNCTION:
        {
            auto fn = std::dynamic_pointer_cast<object::Function>(obj);
            std::map<std::string, std::shared_ptr<Object>> arg_map;

            // First, assign positional arguments
            size_t pos_idx = 0;
            for (size_t i = 0; i < fn->m_parameters.size(); i++)
            {
                std::string param_name = fn->m_parameters[i]->m_value;
                if (param_name == "self") continue; // skip self

                if (pos_idx < node->m_arguments.size())
                {
                    auto arg = eval(node->m_arguments[pos_idx], env);
                    if (is_error(arg)) return arg;
                    arg_map[param_name] = arg;
                    pos_idx++;
                }
            }

            // Then, apply keyword arguments (can override positional)
            for (auto & kv : node->m_kwargs)
            {
                auto arg = eval(kv.second, env);
                if (is_error(arg)) return arg;
                arg_map[kv.first] = arg;
            }

            // Finally, fill in defaults for missing parameters
            for (auto & kv : fn->m_defaults)
            {
                if (arg_map.find(kv.first) == arg_map.end())
                {
                    auto arg = eval(kv.second, env);
                    if (is_error(arg)) return arg;
                    arg_map[kv.first] = arg;
                }
            }

            // Check for missing arguments
            for (size_t i = 0; i < fn->m_parameters.size(); i++)
            {
                std::string param_name = fn->m_parameters[i]->m_value;
                if (param_name == "self") continue;
                if (arg_map.find(param_name) == arg_map.end())
                {
                    return new_error("function arguments missing: %s", param_name.c_str());
                }
            }

            // Build args vector in parameter order
            for (size_t i = 0; i < fn->m_parameters.size(); i++)
            {
                std::string param_name = fn->m_parameters[i]->m_value;
                if (param_name == "self") continue;
                args.push_back(arg_map[param_name]);
            }
            break;
        }
        case Object::OBJECT_BUILTIN:
        {
            for (int i = 0; i < node->m_arguments.size(); i++)
            {
                auto arg = eval(node->m_arguments[i], env);
                if (is_error(arg))
                {
                    return arg;
                }
                args.push_back(arg);
            }
            // Builtin functions don't support kwargs for now
            break;
        }
        case Object::OBJECT_CLASS:
        {
            auto cls = std::dynamic_pointer_cast<object::Class>(obj);
            for (int i = 0; i < node->m_arguments.size(); i++)
            {
                auto arg = eval(node->m_arguments[i], env);
                if (is_error(arg))
                {
                    return arg;
                }
                args.push_back(arg);
            }
            break;
        }
        default:
        {
            return new_error("not a callable object: %s", obj->name().c_str());
        }
    }
    return apply_function(obj, args, env);
}

std::shared_ptr<Object> Evaluator::apply_function(const std::shared_ptr<Object> & fn, const std::vector<std::shared_ptr<Object>> & args, Environment * env)
{
    switch (fn->type())
    {
        case Object::OBJECT_FUNCTION:
        {
            auto func = std::dynamic_pointer_cast<object::Function>(fn);
            auto ext_env = extend_function_env(func, args);
            if (!ext_env)
            {
                return new_error("extend function environment failed");
            }
            auto obj = eval(func->m_body, ext_env);
            if (obj->type() == Object::OBJECT_RETURN)
            {
                auto ret = std::dynamic_pointer_cast<object::Return>(obj);
                return ret->m_value;
            }
            return obj;
        }
        case Object::OBJECT_BUILTIN:
        {
            auto builtin = std::dynamic_pointer_cast<object::Builtin>(fn);
            return builtin->call(args);
        }
        case Object::OBJECT_CLASS:
        {
            auto cls = std::dynamic_pointer_cast<object::Class>(fn);
            auto instance = std::make_shared<object::Instance>(cls);

            // 调用 __init__ 如果存在
            auto init_it = cls->m_methods.find("__init__");
            if (init_it != cls->m_methods.end())
            {
                auto init_fn = init_it->second;
                // 为类方法创建新的环境（使用传入的 env）
                auto ext_env = new Environment(env);
                ext_env->set("self", instance);

                // 设置参数（跳过 self 参数）
                size_t param_idx = 0;
                for (size_t i = 0; i < init_fn->m_parameters.size() && param_idx < args.size(); ++i)
                {
                    if (init_fn->m_parameters[i]->m_value == "self")
                    {
                        continue;
                    }
                    ext_env->set(init_fn->m_parameters[i]->m_value, args[param_idx++]);
                }

                eval(init_fn->m_body, ext_env);
                delete ext_env;
            }

            return instance;
        }
        default:
        {
            return new_error("not a function: %s", fn->name().c_str());
        }
    }
}

Environment * Evaluator::extend_function_env(const std::shared_ptr<object::Function> & fn, const std::vector<std::shared_ptr<Object>> & args)
{
    if (fn->m_parameters.size() != args.size())
    {
        return nullptr;
    }
    auto env = new Environment(fn->m_env);
    for (int i = 0; i < fn->m_parameters.size(); i++)
    {
        env->set(fn->m_parameters[i]->m_value, args[i]);
    }
    return env;
}