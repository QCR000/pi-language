#pragma once

#include <cstring>
#include <cstdint>
#include <vector>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <code/code.h>

namespace pi
{
    namespace code
    {
        class Instruction
        {
        public:
            enum ByteOrder
            {
                BigEndian = 0,
                LittleEndian
            };

            Instruction();
            ~Instruction() = default;

            bool make(Code::Opcode op, const std::vector<int> & operands = {});
            Code::Opcode opcode();
            void write(uint8_t value);
            void write(uint16_t value);
            bool read(uint8_t & value);
            bool read(uint16_t & value);

            int size() const;
            string str();

        private:
            void write(const char * data, int len);
            bool read(char * data, int len);
            ByteOrder byteorder();

        public:
            std::vector<char> m_data;
            ByteOrder m_byteorder;
            int m_offset = 0;
        };
    }
}