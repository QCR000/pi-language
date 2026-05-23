#include <compiler/scope.h>
using namespace pi::compiler;

int Scope::add(const std::shared_ptr<Instruction> & ins)
{
    m_instructions.push_back(ins);
    return (int)m_instructions.size() - 1;
}

int Scope::size() const
{
    return (int)m_instructions.size();
}

void Scope::change_operand(int pos, int operand)
{
    auto opcode = m_instructions[pos]->opcode();
    std::shared_ptr<Instruction> ins(new Instruction());
    ins->make(opcode, {operand});
    m_instructions[pos] = ins;
}

std::shared_ptr<Instruction> Scope::last() const
{
    if (m_instructions.empty())
    {
        return nullptr;
    }
    return m_instructions[m_instructions.size() - 1];
}

void Scope::show() const
{
    std::cout << "instructions:" << std::endl;
    for (int i = 0; i < m_instructions.size(); i++)
    {
        printf("\t%04d %s\n", i, m_instructions[i]->str().c_str());
    }
}