#pragma once

#include <string>
#include <vector>
#include <memory>
#include <map>

#include <token/token.h>
#include <ast/node.h>
#include <ast/block.h>
#include <ast/identifier.h>
#include <ast/function.h>

using std::string;
using std::vector;
using std::shared_ptr;
using std::map;
using namespace pi::token;

namespace pi
{
    namespace ast
    {
        class ClassNode : public Expression
        {
        public:
            ClassNode();
            ~ClassNode() = default;

            virtual Json json() override;

        public:
            // 类名
            shared_ptr<Identifier> m_name;

            // 父类名（可选，为空表示无继承）
            shared_ptr<Identifier> m_base_class;

            // 类体（包含方法定义列表）
            shared_ptr<Block> m_body;

            // 方法列表（从 m_body 中提取）- name -> Function
            map<string, shared_ptr<Function>> m_methods;
        };
    }
}
