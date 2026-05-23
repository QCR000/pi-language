#pragma once

#include <vector>
#include <memory>

namespace pi
{
    namespace compiler
    {
        class Layer
        {
        public:
            Layer() = default;
            ~Layer() = default;

        public:
            std::vector<int> m_breaks;
            std::vector<int> m_continues;
            std::shared_ptr<Layer> m_outer;
        };
    }
}