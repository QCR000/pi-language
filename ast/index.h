#pragma once

#include <ast/node.h>

namespace pi
{
    namespace ast
    {
        class Index : public Expression
        {
        public:
            Index() : Expression(NODE_INDEX) {}
            ~Index() {}

            virtual Json json()
            {
                Json json;
                json["type"] = name();
                json["left"] = m_left->json();
                json["index"] = m_index->json();
                return json;
            }

        public:
            std::shared_ptr<Expression> m_left;
            std::shared_ptr<Expression> m_index;
        };
    }
}
