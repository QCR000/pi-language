#pragma once

#include <ast/node.h>
#include <ast/block.h>
#include <vector>
#include <string>

namespace pi
{
    namespace ast
    {
        class TryNode : public Statement
        {
        public:
            TryNode();
            ~TryNode() = default;

            virtual Json json() override;

        public:
            std::shared_ptr<Block> m_try_block;
            std::vector<std::shared_ptr<Block>> m_catch_blocks;
            std::shared_ptr<Block> m_finally_block;
        };
    }
}