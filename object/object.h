#pragma once

#include <iostream>
#include <algorithm>
#include <stdarg.h>
#include <sstream>
#include <vector>
#include <list>
#include <map>
#include <memory>
#include <string>
using std::string;

namespace pi
{
    namespace object
    {
        class Object
        {
        public:
            enum Type
            {
                OBJECT_ERROR,
                OBJECT_INTEGER,
                OBJECT_FLOAT,
                OBJECT_BOOL,
                OBJECT_STRING,
                OBJECT_NULL,
                OBJECT_BREAK,
                OBJECT_CONTINUE,
                OBJECT_LIST,
                OBJECT_HASH,
                OBJECT_FUNCTION,
                OBJECT_RETURN,
                OBJECT_BUILTIN,
                OBJECT_CLOSURE,
                OBJECT_CLASS,
                OBJECT_INSTANCE,
                OBJECT_MODULE,
            };

            Object() {}
            Object(Type type) : m_type(type) {}
            virtual ~Object() {}

            Type type() const { return m_type; }
            string name() const;
            virtual string str() const = 0;

            static std::shared_ptr<Object> new_error(const char * format, ...);
            static std::shared_ptr<Object> new_integer(int64_t value);
            static std::shared_ptr<Object> new_float(double value);
            static std::shared_ptr<Object> new_bool(bool value);
            static std::shared_ptr<Object> new_string(const string & value);
            static std::shared_ptr<Object> new_null();
            static std::shared_ptr<Object> new_break();
            static std::shared_ptr<Object> new_continue();

        protected:
            Type m_type;
            static std::map<Type, string> m_names;
        };
    }
}
