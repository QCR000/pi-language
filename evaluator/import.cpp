#include <fstream>
#include <sstream>
#include <lexer/lexer.h>
#include <parser/parser.h>
#include <evaluator/evaluator.h>
#include <ast/import_node.h>

using namespace pi::evaluator;
using namespace pi::lexer;
using namespace pi::parser;

std::shared_ptr<Object> Evaluator::eval_import(const std::shared_ptr<ast::ImportNode> & node, Environment * env)
{
    std::string module_name = node->m_module_name;

    // 检查是否已导入
    if (env->get(module_name) != nullptr)
    {
        // 已经导入过，直接返回
        return env->get(module_name);
    }

    // 构建模块路径
    std::string file_path = module_name;
    if (module_name.find(".pi") == std::string::npos)
    {
        file_path = module_name + ".pi";
    }

    // 读取模块文件
    std::ifstream file(file_path);
    if (!file.is_open())
    {
        return new_error("import: cannot find module '%s'", module_name.c_str());
    }

    // 读取文件内容
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string source = buffer.str();
    file.close();

    // 词法分析
    std::shared_ptr<Lexer> lexer(new Lexer(source.c_str(), source.length()));
    std::shared_ptr<Parser> parser(new Parser(lexer));
    auto program = parser->parse_program();

    // 检查语法错误
    auto errors = parser->errors();
    if (!errors.empty())
    {
        std::string error_msg = "import: syntax error in module '" + module_name + "': ";
        for (auto & error : errors)
        {
            error_msg += error + "; ";
        }
        return new_error("%s", error_msg.c_str());
    }

    // 创建一个新的环境用于模块
    // 注意：不使用 parent=env 的方式，因为 module_env 是 shared_ptr
    // 会在函数结束时自动释放，而 Environment 构造函数会将 this 存入 outer 的 m_inner
    // 导致 parent 析构时再次删除已释放的对象
    std::shared_ptr<Environment> module_env(new Environment());

    // 求值模块
    auto result = eval(program, module_env.get());
    if (is_error(result))
    {
        return result;
    }

    // 获取导出名称
    std::string target_name = node->m_alias.empty() ? module_name : node->m_alias;

    // 创建模块对象（Hash）
    std::shared_ptr<object::Hash> hash(new object::Hash());

    // 如果有特定的 imports，导出指定符号
    if (!node->m_imports.empty())
    {
        for (const auto & imp : node->m_imports)
        {
            auto value = module_env->get(imp);
            if (value != nullptr)
            {
                auto hashable = std::dynamic_pointer_cast<Hashable>(value);
                if (hashable)
                {
                    HashPair hash_pair(value, value);
                    hash->m_pairs[hashable->hash()] = hash_pair;
                }
            }
        }
    }
    else
    {
        // 导出所有全局变量
        for (const auto & pair : module_env->m_store)
        {
            auto value = pair.second;
            auto hashable = std::dynamic_pointer_cast<Hashable>(value);
            if (hashable)
            {
                HashPair hash_pair(value, value);
                hash->m_pairs[hashable->hash()] = hash_pair;
            }
        }
    }

    // 将模块存入环境
    env->set(target_name, hash);

    return new_null();
}