#include <code/instruction.h>
using namespace pi::code;

Instruction::Instruction()
{
    m_byteorder = byteorder();
}

bool Instruction::make(Code::Opcode op, const std::vector<int> & operands)
{
    auto & def = Code::lookup(op);
    int len = 1;
    for (auto width : def.m_operand_widths)
    {
        len += width;
    }
    m_data.reserve(len);
    write(uint8_t(op));
    for (auto i = 0; i < operands.size(); i++)
    {
        auto width = def.m_operand_widths[i];
        switch (width)
        {
            case 1:
            {
                write(uint8_t(operands[i]));
                break;
            }
            case 2:
            {
                write(uint16_t(operands[i]));
                break;
            }
            default:
                break;
        }
    }
    return true;
}

Code::Opcode Instruction::opcode()
{
    m_offset = 0;
    uint8_t op = 0;
    read(op);
    return (Code::Opcode)op;
}

int Instruction::size() const
{
    return (int)m_data.size();
}

string Instruction::str()
{
    std::ostringstream oss;
    m_offset = 0;
    uint8_t op;
    read(op);
    auto def = Code::lookup((Code::Opcode)op);
    oss << def.m_name;

    for (auto i = 0; i < def.m_operand_widths.size(); i++)
    {
        auto width = def.m_operand_widths[i];
        switch (width)
        {
            case 1:
            {
                uint8_t value = 0;
                read(value);
                oss << " " << (int)value;
                break;
            }
            case 2:
            {
                uint16_t value = 0;
                read(value);
                oss << " " << (int)value;
                break;
            }
            default:
                break;
        }
    }
    return oss.str();
}

void Instruction::write(const char * data, int len)
{
    int size = (int)m_data.size();
    m_data.resize(size + len);
    std::memcpy(&m_data[size], data, len);
}

void Instruction::write(uint8_t value)
{
    write((char *)&value, sizeof(uint8_t));
}

void Instruction::write(uint16_t value)
{
    if (m_byteorder == ByteOrder::BigEndian)
    {
        char * first = (char *)&value;
        char * last = first + sizeof(uint16_t);
        std::reverse(first, last);
    }
    write((char *)&value, sizeof(uint16_t));
}

bool Instruction::read(char * data, int len)
{
    std::memcpy(data, (char *)&m_data[m_offset], len);
    m_offset += len;
    return true;
}

bool Instruction::read(uint8_t & value)
{
    value = m_data[m_offset];
    m_offset++;
    return true;
}

bool Instruction::read(uint16_t & value)
{
    value = *((int16_t *)(&m_data[m_offset]));
    if (m_byteorder == ByteOrder::BigEndian)
    {
        char * first = (char *)&value;
        char * last = first + sizeof(uint16_t);
        std::reverse(first, last);
    }
    m_offset += 2;
    return true;
}

Instruction::ByteOrder Instruction::byteorder()
{
    int n = 0x12345678;
    char str[4] = {0};
    memcpy(str, &n, sizeof(int));
    if (str[0] == 0x12)
    {
        return ByteOrder::BigEndian;
    }
    else
    {
        return ByteOrder::LittleEndian;
    }
}
