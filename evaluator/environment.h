#pragma once

#include <iostream>
#include <map>
#include <string>
using std::string;

#include <object/object.h>
using namespace pi::object;

namespace pi
{
    namespace evaluator
    {
        class Environment
        {
        public:
            Environment() : m_outer(nullptr) {}
            Environment(Environment * outer) : m_outer(outer)
            {
                outer->m_inner.push_back(this);
            }
            ~Environment()
            {
                for (auto & env : m_inner)
                {
                    delete env;
                    env = nullptr;
                }
                m_inner.clear();
                clear();
            }

            std::shared_ptr<Object> get(const string & name)
            {
                auto it = m_store.find(name);
                if (it != m_store.end())
                {
                    return it->second;
                }
                if (m_outer)
                {
                    return m_outer->get(name);
                }
                return nullptr;
            }

            void set(const string & name, const std::shared_ptr<Object> & value)
            {
                m_store[name] = value;
            }

            bool has(const string & name)
            {
                auto it = m_store.find(name);
                if (it != m_store.end())
                {
                    return true;
                }
                if (m_outer)
                {
                    return m_outer->has(name);
                }
                return false;
            }

            void remove(const string & name)
            {
                auto it = m_store.find(name);
                if (it != m_store.end())
                {
                    m_store.erase(it);
                }
            }

            void clear()
            {
                m_store.clear();
            }

            std::map<string, std::shared_ptr<Object>> & all()
            {
                return m_store;
            }

        private:
        public:
            std::map<string, std::shared_ptr<Object>> m_store;
        private:
            Environment * m_outer;
            std::vector<Environment *> m_inner;
        };
    }
}