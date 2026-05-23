#pragma once

#include <vector>
#include <memory>
#include <object/closure.h>
using namespace pi::object;

namespace pi
{
    namespace vm
    {
        class Frame
        {
        public:
            Frame() = default;
            ~Frame() = default;

        public:
            std::shared_ptr<object::Closure> m_cl;
            int m_base_pointer = 0;
            int m_ip = 0;
            std::shared_ptr<Frame> m_outer;
        };
    }
}