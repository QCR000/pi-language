#include <vm/vm.h>
using namespace pi::vm;

VM::VM()
{
    std::shared_ptr<Frame> frame(new Frame());
    m_frame = frame;

    std::shared_ptr<object::Closure> cl(new object::Closure());
    m_frame->m_cl = cl;
}

void VM::run()
{
    while (m_frame->m_ip < m_frame->m_cl->m_instructions.size())
    {
        auto ins = m_frame->m_cl->m_instructions[m_frame->m_ip++];
        auto op = ins->opcode();
        switch (op)
        {
            case Code::OP_LOAD:
            {
                uint16_t val = 0;
                ins->read(val);
                push(m_constants[val]);
                break;
            }
            case Code::OP_POP:
            {
                pop();
                break;
            }
            case Code::OP_ADD:
            case Code::OP_SUB:
            case Code::OP_MUL:
            case Code::OP_DIV:
            case Code::OP_MOD:
            {
                run_binary_operation(op);
                break;
            }
            case Code::OP_MINUS:
            {
                run_minus_operation();
                break;
            }
            case Code::OP_TILDE:
            {
                run_tilde_operation();
                break;
            }
            case Code::OP_BIT_AND:
            case Code::OP_BIT_OR:
            case Code::OP_BIT_XOR:
            {
                run_bit_logic_operation(op);
                break;
            }
            case Code::OP_BIT_LSHIFT:
            case Code::OP_BIT_RSHIFT:
            {
                run_bit_shift_operation(op);
                break;
            }
            case Code::OP_TRUE:
            {
                push_bool(true);
                break;
            }
            case Code::OP_FALSE:
            {
                push_bool(false);
                break;
            }
            case Code::OP_LT:
            case Code::OP_LE:
            case Code::OP_GT:
            case Code::OP_GE:
            case Code::OP_EQ:
            case Code::OP_NE:
            {
                run_compare_operation(op);
                break;
            }
            case Code::OP_AND:
            case Code::OP_OR:
            {
                run_logic_operation(op);
                break;
            }
            case Code::OP_NOT:
            {
                run_not_operation();
                break;
            }
            case Code::OP_NULL:
            {
                push_null();
                break;
            }
            case Code::OP_GET_GLOBAL:
            {
                uint16_t val = 0;
                ins->read(val);
                auto obj = m_globals[val];
                push(obj);
                break;
            }
            case Code::OP_SET_GLOBAL:
            {
                uint16_t val = 0;
                ins->read(val);
                m_globals[val] = pop();
                break;
            }
            case Code::OP_INCREASE:
            {
                run_increase_operation();
                break;
            }
            case Code::OP_DECREASE:
            {
                run_decrease_operation();
                break;
            }
            case Code::OP_JUMP:
            {
                uint16_t pos = 0;
                ins->read(pos);
                m_frame->m_ip = pos;
                break;
            }
            case Code::OP_JUMP_TRUE:
            {
                auto obj = pop();
                if (is_true(obj))
                {
                    uint16_t pos = 0;
                    ins->read(pos);
                    m_frame->m_ip = pos;
                }
                break;
            }
            case Code::OP_JUMP_FALSE:
            {
                auto obj = pop();
                if (!is_true(obj))
                {
                    uint16_t pos = 0;
                    ins->read(pos);
                    m_frame->m_ip = pos;
                }
                break;
            }
            case Code::OP_LIST:
            {
                uint16_t num = 0;
                ins->read(num);
                run_list_operation(num);
                break;
            }
            case Code::OP_HASH:
            {
                uint16_t num = 0;
                ins->read(num);
                run_hash_operation(num);
                break;
            }
            case Code::OP_INDEX:
            {
                run_index_operation();
                break;
            }
            case Code::OP_INDEX_ASSIGN:
            {
                run_index_assign_operation();
                break;
            }
            case Code::OP_PROPERTY:
            {
                run_property_operation();
                break;
            }
            case Code::OP_PROPERTY_ASSIGN:
            {
                run_property_assign_operation();
                break;
            }
            case Code::OP_IN:
            {
                run_in_operation();
                break;
            }
            case Code::OP_CALL:
            {
                uint8_t num = 0;
                ins->read(num);
                run_call_operation(num);
                break;
            }
            case Code::OP_GET_LOCAL:
            {
                uint8_t pos = 0;
                ins->read(pos);
                auto obj = m_stack[m_frame->m_base_pointer + pos];
                push(obj);
                break;
            }
            case Code::OP_SET_LOCAL:
            {
                uint8_t pos = 0;
                ins->read(pos);
                m_stack[m_frame->m_base_pointer + pos] = pop();
                break;
            }
            case Code::OP_RETURN:
            {
                auto ret = pop();
                auto frame = pop_frame();
                m_stack.resize(frame->m_base_pointer - 1);
                push(ret);
                break;
            }
            case Code::OP_CLOSURE:
            {
                uint16_t idx = 0;
                ins->read(idx);
                run_closure_operation(idx);
                break;
            }
            case Code::OP_GET_FREE:
            {
                uint8_t idx = 0;
                ins->read(idx);
                auto obj = m_frame->m_cl->m_frees[idx];
                push(obj);
                break;
            }
            case Code::OP_GET_BUILTIN:
            {
                uint8_t idx = 0;
                ins->read(idx);
                auto obj = object::Builtin::find(idx);
                push(obj);
                break;
            }
            case Code::OP_METHOD:
            {
                uint8_t num = 0;
                ins->read(num);
                run_method_operation(num);
                break;
            }
            case Code::OP_NEXT:
            {
                run_next_operation();
                break;
            }
            case Code::OP_RESET:
            {
                run_reset_operation();
                break;
            }
            default:
            {
                auto code = Code::lookup(op);
                throw std::logic_error("operation undefined: opcode=" + code.m_name);
            }
        }
    }
}

void VM::push(const std::shared_ptr<Object> & obj)
{
    m_stack.push_back(obj);
}

void VM::push_integer(int64_t value)
{
    push(Object::new_integer(value));
}

void VM::push_float(double value)
{
    push(Object::new_float(value));
}

void VM::push_bool(bool value)
{
    push(Object::new_bool(value));
}

void VM::push_null()
{
    push(Object::new_null());
}

void VM::push_string(const string & value)
{
    push(Object::new_string(value));
}

void VM::push_error(const char * format, ...)
{
    char buf[1024] = {0};
    va_list arg_ptr;
    va_start(arg_ptr, format);
    vsnprintf(buf, sizeof(buf), format, arg_ptr);
    va_end(arg_ptr);

    std::shared_ptr<object::Error> obj(new object::Error());
    obj->m_message = buf;
    push(obj);
}

std::shared_ptr<Object> VM::last_pop()
{
    return m_last_pop;
}

std::shared_ptr<Object> VM::top()
{
    if (m_stack.empty())
    {
        return nullptr;
    }
    return m_stack.back();
}

std::shared_ptr<Object> VM::pop()
{
    if (m_stack.empty())
    {
        return nullptr;
    }
    auto obj = m_stack.back();
    m_stack.pop_back();
    if (is_error(obj))
    {
        throw std::logic_error(obj->str());
    }
    m_last_pop = obj;
    return obj;
}

bool VM::is_error(const std::shared_ptr<Object> & obj)
{
    return obj->type() == Object::OBJECT_ERROR;
}

bool VM::is_true(const std::shared_ptr<Object> & obj)
{
    switch (obj->type())
    {
        case Object::OBJECT_NULL:
        {
            return false;
        }
        case Object::OBJECT_BOOL:
        {
            auto b = std::dynamic_pointer_cast<object::Bool>(obj);
            return b->m_value;
        }
        default:
            return true;
    }
}

bool VM::is_null(const std::shared_ptr<Object> & obj)
{
    return obj->type() == Object::OBJECT_NULL;
}

std::shared_ptr<Object> VM::cast_from_integer_to_float(const std::shared_ptr<Object> & obj)
{
    auto i = std::dynamic_pointer_cast<object::Integer>(obj);
    std::shared_ptr<object::Float> f(new object::Float((double)i->m_value));
    return f;
}

void VM::push_frame(const std::shared_ptr<Frame> & frame)
{
    frame->m_outer = m_frame;
    m_frame = frame;
}

std::shared_ptr<Frame> VM::pop_frame()
{
    auto frame = m_frame;
    m_frame = frame->m_outer;
    return frame;
}

void VM::show() const
{
    std::cout << "globals:" << std::endl;
    for (int i = 0; i < m_globals.size(); i++)
    {
        if (m_globals[i])
        {
            printf("\tglobals[%d]=%s\n", i, m_globals[i]->str().c_str());
        }
    }
    std::cout << std::endl;
    std::cout << "stack: size=" << m_stack.size() << std::endl;
    for (auto & obj : m_stack)
    {
        if (obj)
        {
            std::cout << "\t" << obj->str() << std::endl;
        }
        else
        {
            std::cout << "\tnullptr" << std::endl;
        }
    }
    std::cout << std::endl;
}
