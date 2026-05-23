#pragma once

#include <ast/node.h>

namespace pi
{
    namespace ast
    {
        class ThrowNode : public Expression
        {
        public:
            ThrowNode() : Expression(NODE_THROW) {}
            ~ThrowNode() {}

            virtual Json json() override;

        public:
            std::shared_ptr<Expression> m_expression;
        };
    }
}