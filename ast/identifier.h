#pragma once

#include <ast/node.h>

namespace pi
{
    namespace ast
    {
        class Identifier : public Expression
        {
        public:
            Identifier() : Expression(NODE_IDENTIFIER) {}
            ~Identifier() {}

            virtual Json json()
            {
                Json json;
                json["type"] = name();
                json["value"] = m_value;
                return json;
            }

        public:
            string m_value;
        };
    }
}
