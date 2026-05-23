#pragma once

#include <iostream>
#include <object/object.h>

namespace pi
{
    namespace object
    {
        class Builtin : public Object
        {
        public:
            Builtin() : Object(OBJECT_BUILTIN) {}
            ~Builtin() {}

            typedef std::shared_ptr<Object> (Builtin::*method)(const std::vector<std::shared_ptr<Object>> &);

            virtual string str() const
            {
                return "<builtin:" + m_name + ">";
            }

            static std::shared_ptr<Builtin> find(const string & name);
            static std::shared_ptr<Builtin> find(int idx);
            std::shared_ptr<Object> call(const std::vector<std::shared_ptr<Object>> & args);

        private:
            std::shared_ptr<Object> _print(const std::vector<std::shared_ptr<Object>> & args);
            std::shared_ptr<Object> _type(const std::vector<std::shared_ptr<Object>> & args);
            std::shared_ptr<Object> _len(const std::vector<std::shared_ptr<Object>> & args);
            std::shared_ptr<Object> _int(const std::vector<std::shared_ptr<Object>> & args);
            std::shared_ptr<Object> _float(const std::vector<std::shared_ptr<Object>> & args);
            std::shared_ptr<Object> _str(const std::vector<std::shared_ptr<Object>> & args);
            std::shared_ptr<Object> _exit(const std::vector<std::shared_ptr<Object>> & args);

        public:
            string m_name;
            static std::map<string, method> m_methods;

            // builtin table use for vm
            static std::vector<string> m_builtins;
        };
    }
}
