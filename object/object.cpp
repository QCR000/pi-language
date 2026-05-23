#include <object/object.h>
#include <object/error.h>
#include <object/integer.h>
#include <object/float.h>
#include <object/bool.h>
#include <object/string.h>
#include <object/null.h>
#include <object/break.h>
#include <object/continue.h>
using namespace pi::object;

std::map<Object::Type, string> Object::m_names = {
    {OBJECT_ERROR,      "error"},
    {OBJECT_INTEGER,    "integer"},
    {OBJECT_FLOAT,      "float"},
    {OBJECT_BOOL,       "bool"},
    {OBJECT_STRING,     "string"},
    {OBJECT_NULL,       "null"},
    {OBJECT_BREAK,      "break"},
    {OBJECT_CONTINUE,   "continue"},
    {OBJECT_LIST,       "list"},
    {OBJECT_HASH,       "hash"},
    {OBJECT_FUNCTION,   "function"},
    {OBJECT_RETURN,     "return"},
    {OBJECT_BUILTIN,    "builtin"},
    {OBJECT_CLOSURE,    "closure"},
    {OBJECT_CLASS,      "class"},
    {OBJECT_INSTANCE,   "instance"},
    {OBJECT_MODULE,    "module"},
};

string Object::name() const
{
    auto it = m_names.find(m_type);
    if (it != m_names.end())
    {
        return it->second;
    }
    return "";
}

std::shared_ptr<Object> Object::new_error(const char * format, ...)
{
    char buf[1024] = {0};
    va_list arg_ptr;
    va_start(arg_ptr, format);
    vsnprintf(buf, sizeof(buf), format, arg_ptr);
    va_end(arg_ptr);

    std::shared_ptr<Error> obj(new Error());
    obj->m_message = buf;
    return obj;
}

std::shared_ptr<Object> Object::new_integer(int64_t value)
{
    return std::shared_ptr<Integer>(new Integer(value));
}

std::shared_ptr<Object> Object::new_float(double value)
{
    return std::shared_ptr<Float>(new Float(value));
}

std::shared_ptr<Object> Object::new_bool(bool value)
{
    return std::shared_ptr<Bool>(new Bool(value));
}

std::shared_ptr<Object> Object::new_string(const string & value)
{
    return std::shared_ptr<String>(new String(value));
}

std::shared_ptr<Object> Object::new_null()
{
    return std::shared_ptr<Null>(new Null());
}

std::shared_ptr<Object> Object::new_break()
{
    return std::shared_ptr<Break>(new Break());
}

std::shared_ptr<Object> Object::new_continue()
{
    return std::shared_ptr<Continue>(new Continue());
}