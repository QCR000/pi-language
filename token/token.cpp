#include <token/token.h>
using namespace pi::token;

std::map<Token::Type, string> Token::m_names = {
    {TOKEN_ILLEGAL,             "illegal"},
    {TOKEN_EOF,                 "eof"},
    {TOKEN_INTEGER,             "integer"},
    {TOKEN_FLOAT,               "float"},
    {TOKEN_STRING,              "string"},
    {TOKEN_PLUS,                "+"},
    {TOKEN_MINUS,               "-"},
    {TOKEN_ASTERISK,            "*"},
    {TOKEN_SLASH,               "/"},
    {TOKEN_MODULO,              "%"},
    {TOKEN_TILDE,               "~"},
    {TOKEN_BIT_AND,             "&"},
    {TOKEN_BIT_OR,              "|"},
    {TOKEN_BIT_XOR,             "^"},
    {TOKEN_BIT_LSHIFT,          "<<"},
    {TOKEN_BIT_RSHIFT,          ">>"},
    {TOKEN_LT,                  "<"},
    {TOKEN_GT,                  ">"},
    {TOKEN_LE,                  "<="},
    {TOKEN_GE,                  ">="},
    {TOKEN_EQ,                  "=="},
    {TOKEN_NE,                  "!="},
    {TOKEN_AND,                 "&&"},
    {TOKEN_OR,                  "||"},
    {TOKEN_NOT,                 "!"},
    {TOKEN_LPAREN,              "("},
    {TOKEN_RPAREN,              ")"},
    {TOKEN_LBRACKET,            "["},
    {TOKEN_RBRACKET,            "]"},
    {TOKEN_LBRACE,              "{"},
    {TOKEN_RBRACE,              "}"},
    {TOKEN_SEMICOLON,           ";"},
    {TOKEN_IDENTIFIER,          "identifier"},
    {TOKEN_TRUE,                "true"},
    {TOKEN_FALSE,               "false"},
    {TOKEN_NULL,                "null"},
    {TOKEN_ASSIGN,              "="},
    {TOKEN_PLUS_ASSIGN,         "+="},
    {TOKEN_MINUS_ASSIGN,        "-="},
    {TOKEN_ASTERISK_ASSIGN,     "*="},
    {TOKEN_SLASH_ASSIGN,        "/="},
    {TOKEN_MODULO_ASSIGN,       "%="},
    {TOKEN_BIT_AND_ASSIGN,      "&="},
    {TOKEN_BIT_OR_ASSIGN,       "|="},
    {TOKEN_BIT_XOR_ASSIGN,      "^="},
    {TOKEN_BIT_LSHIFT_ASSIGN,   "<<="},
    {TOKEN_BIT_RSHIFT_ASSIGN,   ">>="},
    {TOKEN_INCREASE,            "++"},
    {TOKEN_DECREASE,            "--"},
    {TOKEN_QUESTION,            "?"},
    {TOKEN_COLON,               ":"},
    {TOKEN_IF,                  "if"},
    {TOKEN_ELSE,                "else"},
    {TOKEN_BREAK,               "break"},
    {TOKEN_CONTINUE,            "continue"},
    {TOKEN_WHILE,               "while"},
    {TOKEN_FOR,                 "for"},
    {TOKEN_SWITCH,              "switch"},
    {TOKEN_CASE,                "case"},
    {TOKEN_DEFAULT,             "default"},
    {TOKEN_COMMA,               ","},
    {TOKEN_DOT,                 "."},
    {TOKEN_IN,                  "in"},
    {TOKEN_FUNCTION,            "function"},
    {TOKEN_RETURN,              "return"},
    {TOKEN_CLASS,               "class"},
    {TOKEN_SELF,                "self"},
    {TOKEN_SUPER,               "super"},
    {TOKEN_DEF,                 "def"},
    {TOKEN_LET,                 "let"},
    {TOKEN_TRY,                 "try"},
    {TOKEN_CATCH,               "catch"},
    {TOKEN_THROW,               "throw"},
    {TOKEN_RAISE,               "raise"},
    {TOKEN_FINALLY,             "finally"},
    {TOKEN_IMPORT,              "import"},
    {TOKEN_FROM,                "from"},
    {TOKEN_AS,                  "as"},
};

std::map<string, Token::Type> Token::m_keywords = {
    {"true",        TOKEN_TRUE},
    {"false",       TOKEN_FALSE},
    {"null",        TOKEN_NULL},
    {"if",          TOKEN_IF},
    {"else",        TOKEN_ELSE},
    {"break",       TOKEN_BREAK},
    {"continue",    TOKEN_CONTINUE},
    {"while",       TOKEN_WHILE},
    {"for",         TOKEN_FOR},
    {"switch",      TOKEN_SWITCH},
    {"case",        TOKEN_CASE},
    {"default",     TOKEN_DEFAULT},
    {"in",          TOKEN_IN},
    {"fn",          TOKEN_FUNCTION},
    {"return",      TOKEN_RETURN},
    {"class",       TOKEN_CLASS},
    {"def",         TOKEN_DEF},
    {"self",        TOKEN_SELF},
    {"super",       TOKEN_SUPER},
    {"let",         TOKEN_LET},
    {"try",         TOKEN_TRY},
    {"catch",       TOKEN_CATCH},
    {"throw",       TOKEN_THROW},
    {"raise",       TOKEN_RAISE},
    {"finally",     TOKEN_FINALLY},
    {"import",     TOKEN_IMPORT},
    {"from",       TOKEN_FROM},
    {"as",         TOKEN_AS},
};

Token::Token() : m_type(TOKEN_ILLEGAL), m_line(0), m_column(0)
{
}

Token::Token(Type type, const string & literal, int line, int column) : m_type(type), m_literal(literal), m_line(line), m_column(column)
{
}

Token::Type Token::type() const
{
    return m_type;
}

string Token::name() const
{
    auto it = m_names.find(m_type);
    if (it != m_names.end())
    {
        return it->second;
    }
    return "";
}

string Token::literal() const
{
    return m_literal;
}

int Token::line() const
{
    return m_line;
}

int Token::column() const
{
    return m_column;
}

void Token::show() const
{
    printf("type=%d name=%s literal=%s\n", m_type, name().c_str(), literal().c_str());
}

Json Token::json() const
{
    Json json;
    json["type"] = name();
    json["literal"] = m_literal;
    json["line"] = m_line;
    json["column"] = m_column;
    return json;
}

Token & Token::operator = (const Token & other)
{
    if (this == &other)
    {
        return *this;
    }
    m_type = other.m_type;
    m_literal = other.m_literal;
    m_line = other.m_line;
    m_column = other.m_column;
    return *this;
}

Token::Type Token::lookup(const string & identifier)
{
    auto it = m_keywords.find(identifier);
    if (it != m_keywords.end())
    {
        return it->second;
    }
    return TOKEN_IDENTIFIER;
}

string Token::name(Type type)
{
    auto it = m_names.find(type);
    if (it != m_names.end())
    {
        return it->second;
    }
    return "";
}