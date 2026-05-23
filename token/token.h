#pragma once

#include <map>
#include <list>
#include <sstream>
#include <string>
using std::string;

#include <json/json.h>
using namespace yazi::json;

namespace pi
{
    namespace token
    {
        class Token
        {
        public:
            enum Type
            {
                TOKEN_ILLEGAL = 0,          // illegal
                TOKEN_EOF,                  // eof
                TOKEN_INTEGER,              // integer
                TOKEN_FLOAT,                // float
                TOKEN_STRING,               // string
                TOKEN_PLUS,                 // +
                TOKEN_MINUS,                // -
                TOKEN_ASTERISK,             // *
                TOKEN_SLASH,                // /
                TOKEN_MODULO,               // %
                TOKEN_TILDE,                // ~
                TOKEN_BIT_AND,              // &
                TOKEN_BIT_OR,               // |
                TOKEN_BIT_XOR,              // ^
                TOKEN_BIT_LSHIFT,           // <<
                TOKEN_BIT_RSHIFT,           // >>
                TOKEN_LT,                   // <
                TOKEN_GT,                   // >
                TOKEN_LE,                   // <=
                TOKEN_GE,                   // >=
                TOKEN_EQ,                   // ==
                TOKEN_NE,                   // !=
                TOKEN_AND,                  // &&
                TOKEN_OR,                   // ||
                TOKEN_NOT,                  // !
                TOKEN_LPAREN,               // (
                TOKEN_RPAREN,               // )
                TOKEN_LBRACKET,             // [
                TOKEN_RBRACKET,             // ]
                TOKEN_LBRACE,               // {
                TOKEN_RBRACE,               // }
                TOKEN_SEMICOLON,            // ;
                TOKEN_IDENTIFIER,           // identifier
                TOKEN_TRUE,                 // true
                TOKEN_FALSE,                // false
                TOKEN_NULL,                 // null
                TOKEN_ASSIGN,               // =
                TOKEN_PLUS_ASSIGN,          // +=
                TOKEN_MINUS_ASSIGN,         // -=
                TOKEN_ASTERISK_ASSIGN,      // *=
                TOKEN_SLASH_ASSIGN,         // /=
                TOKEN_MODULO_ASSIGN,        // %=
                TOKEN_BIT_AND_ASSIGN,       // &=
                TOKEN_BIT_OR_ASSIGN,        // |=
                TOKEN_BIT_XOR_ASSIGN,       // ^=
                TOKEN_BIT_LSHIFT_ASSIGN,    // <<=
                TOKEN_BIT_RSHIFT_ASSIGN,    // >>=
                TOKEN_INCREASE,             // ++
                TOKEN_DECREASE,             // --
                TOKEN_QUESTION,             // ?
                TOKEN_COLON,                // :
                TOKEN_IF,                   // if
                TOKEN_ELSE,                 // else
                TOKEN_BREAK,                // break
                TOKEN_CONTINUE,             // continue
                TOKEN_WHILE,                // while
                TOKEN_FOR,                  // for
                TOKEN_SWITCH,               // switch
                TOKEN_CASE,                 // case
                TOKEN_DEFAULT,              // default
                TOKEN_COMMA,                // ,
                TOKEN_DOT,                  // .
                TOKEN_IN,                   // in
                TOKEN_FUNCTION,             // function
                TOKEN_RETURN,               // return
                TOKEN_CLASS,                // class
                TOKEN_SELF,                 // self
                TOKEN_SUPER,                // super
                TOKEN_DEF,                  // def
                TOKEN_LET,                  // let
                TOKEN_TRY,                  // try
                TOKEN_CATCH,                // catch
                TOKEN_THROW,                // throw
                TOKEN_RAISE,                 // raise
                TOKEN_FINALLY,              // finally
                TOKEN_IMPORT,               // import
                TOKEN_FROM,                 // from
                TOKEN_AS,                   // as
            };

            Token();
            Token(Type type, const string & literal, int line, int column);
            ~Token() = default;

            Type type() const;
            string name() const;
            string literal() const;
            int line() const;
            int column() const;
            void show() const;
            Json json() const;

            Token & operator = (const Token & other);
            static Type lookup(const string & identifier);
            static string name(Type type);

        private:
            Type m_type;
            string m_literal;
            int m_line;
            int m_column;
            static std::map<Type, string> m_names;
            static std::map<string, Type> m_keywords;
        };
    }
}
