#pragma once

#include <object/object.h>
#include <object/function.h>
#include <map>
#include <string>
#include <memory>
#include <vector>

#include <ast/header.h>
using namespace pi::ast;

#include <evaluator/environment.h>
using namespace pi::evaluator;

namespace pi
{
    namespace object
    {
        class Instance;

        class Class : public Object
        {
        public:
            Class();
            ~Class() {}

            virtual string str() const override
            {
                return "<class " + m_name + ">";
            }

        public:
            std::string m_name;                                    // 类名
            std::shared_ptr<Class> m_base_class;                  // 父类
            std::map<std::string, std::shared_ptr<ast::Function>> m_methods;  // 方法
            std::map<std::string, std::shared_ptr<Object>> m_properties; // 类属性
        };

        class Instance : public Object
        {
        public:
            Instance() : Object(OBJECT_INSTANCE) {}
            Instance(std::shared_ptr<Class> cls);
            ~Instance() {}

            virtual string str() const override
            {
                return "<instance of " + m_class->m_name + ">";
            }

            std::shared_ptr<Object> get_property(const std::string & name);
            void set_property(const std::string & name, std::shared_ptr<Object> value);
            std::shared_ptr<Object> call_method(const std::string & name, const std::vector<std::shared_ptr<Object>> & args, Environment * env);

        public:
            std::shared_ptr<Class> m_class;                               // 类
            std::map<std::string, std::shared_ptr<Object>> m_properties; // 实例属性
        };
    }
}