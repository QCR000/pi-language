#pragma once

#include <ast/node.h>

namespace pi
{
    namespace ast
    {
        class Block : public Statement
        {
        public:
            Block() : Statement(NODE_BLOCK) {}
            ~Block() {}

            virtual Json json()
            {
                Json json;
                json["type"] = name();
                Json statements;
                for (auto stat : m_statements)
                {
                    statements.append(stat->json());
                }
                json["statements"] = statements;
                return json;
            }
        public:
            std::list<std::shared_ptr<Statement>> m_statements;
        };
    }
}
