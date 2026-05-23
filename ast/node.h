#pragma once

#include <iostream>
#include <stdint.h>
#include <map>
#include <list>
#include <vector>
#include <memory>
#include <typeinfo>

#include <string>
using std::string;

#include <token/token.h>
using namespace pi::token;

#include <json/json.h>
using namespace yazi::json;

namespace pi
{
    namespace ast
    {
        class Node
        {
        public:
            enum Type
            {
                NODE_INTEGER = 0,
                NODE_FLOAT,
                NODE_BOOL,
                NODE_INFIX,
                NODE_EXPRESSION_STATEMENT,
                NODE_PROGRAM,
                NODE_PREFIX,
                NODE_STRING,
                NODE_NULL,
                NODE_IDENTIFIER,
                NODE_ASSIGN,
                NODE_COMPOUND,
                NODE_POSTFIX,
                NODE_TERNARY,
                NODE_BLOCK,
                NODE_IF,
                NODE_SCENARIO,
                NODE_BREAK,
                NODE_CONTINUE,
                NODE_WHILE,
                NODE_FOR,
                NODE_SWITCH,
                NODE_CASE,
                NODE_LIST,
                NODE_INDEX,
                NODE_HASH,
                NODE_PROPERTY,
                NODE_IN,
                NODE_FUNCTION,
                NODE_RETURN,
                NODE_CALL,
                NODE_METHOD,
                NODE_FOREACH,
                NODE_CLASS,
                NODE_TRY,
                NODE_THROW,
                NODE_IMPORT,
            };

            Node() {}
            Node(Type type) : m_type(type) {}
            virtual ~Node() {}

            Type type() const { return m_type; }
            string name() const;
            virtual Json json() = 0;

        public:
            Type m_type;
            Token m_token;
            static std::map<Type, string> m_names;
        };

        class Expression : public Node
        {
        public:
            Expression() : Node() {}
            Expression(Type type) : Node(type) {}
            ~Expression() {}
        };

        class Statement : public Node
        {
        public:
            Statement() : Node() {}
            Statement(Type type) : Node(type) {}
            ~Statement() {}
        };
    }
}
