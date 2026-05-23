#include <parser/parser.h>
using namespace pi::parser;

std::map<Token::Type, int> Parser::m_precedences = {
    {Token::TOKEN_COMMA,               LOWEST},
    {Token::TOKEN_PLUS,                 SUM},
    {Token::TOKEN_MINUS,                SUM},
    {Token::TOKEN_ASTERISK,             PRODUCT},
    {Token::TOKEN_SLASH,                PRODUCT},
    {Token::TOKEN_MODULO,               PRODUCT},
    {Token::TOKEN_TILDE,                PREFIX},
    {Token::TOKEN_NOT,                  PREFIX},
    {Token::TOKEN_BIT_AND,              LOGIC},
    {Token::TOKEN_BIT_OR,               LOGIC},
    {Token::TOKEN_BIT_XOR,              LOGIC},
    {Token::TOKEN_BIT_LSHIFT,           LOGIC},
    {Token::TOKEN_BIT_RSHIFT,           LOGIC},
    {Token::TOKEN_AND,                  LOGIC},
    {Token::TOKEN_OR,                   LOGIC},
    {Token::TOKEN_EQ,                   COMPARE},
    {Token::TOKEN_NE,                   COMPARE},
    {Token::TOKEN_LT,                   COMPARE},
    {Token::TOKEN_LE,                   COMPARE},
    {Token::TOKEN_GT,                   COMPARE},
    {Token::TOKEN_GE,                   COMPARE},
    {Token::TOKEN_ASSIGN,               ASSIGN},
    {Token::TOKEN_PLUS_ASSIGN,          ASSIGN},
    {Token::TOKEN_MINUS_ASSIGN,         ASSIGN},
    {Token::TOKEN_ASTERISK_ASSIGN,      ASSIGN},
    {Token::TOKEN_SLASH_ASSIGN,         ASSIGN},
    {Token::TOKEN_MODULO_ASSIGN,        ASSIGN},
    {Token::TOKEN_BIT_AND_ASSIGN,       ASSIGN},
    {Token::TOKEN_BIT_OR_ASSIGN,        ASSIGN},
    {Token::TOKEN_BIT_XOR_ASSIGN,       ASSIGN},
    {Token::TOKEN_BIT_LSHIFT_ASSIGN,    ASSIGN},
    {Token::TOKEN_BIT_RSHIFT_ASSIGN,    ASSIGN},
    {Token::TOKEN_QUESTION,             TERNARY},
    {Token::TOKEN_LBRACKET,             INDEX},
    {Token::TOKEN_DOT,                  DOT},
    {Token::TOKEN_IN,                   IN},
    {Token::TOKEN_LPAREN,               CALL},
};

std::map<Token::Type, Parser::prefix_parse_fn> Parser::m_prefix_parse_fns = {
    {Token::TOKEN_INTEGER,              &Parser::parse_integer},
    {Token::TOKEN_FLOAT,                &Parser::parse_float},
    {Token::TOKEN_LPAREN,               &Parser::parse_group},
    {Token::TOKEN_MINUS,                &Parser::parse_prefix},
    {Token::TOKEN_TILDE,                &Parser::parse_prefix},
    {Token::TOKEN_NOT,                  &Parser::parse_prefix},
    {Token::TOKEN_TRUE,                 &Parser::parse_bool},
    {Token::TOKEN_FALSE,                &Parser::parse_bool},
    {Token::TOKEN_STRING,               &Parser::parse_string},
    {Token::TOKEN_NULL,                 &Parser::parse_null},
    {Token::TOKEN_IDENTIFIER,           &Parser::parse_identifier},
    {Token::TOKEN_IF,                   &Parser::parse_if},
    {Token::TOKEN_WHILE,                &Parser::parse_while},
    {Token::TOKEN_FOR,                  &Parser::parse_for},
    {Token::TOKEN_SWITCH,               &Parser::parse_switch},
    {Token::TOKEN_LBRACKET,             &Parser::parse_list},
    {Token::TOKEN_LBRACE,               &Parser::parse_hash},
    {Token::TOKEN_FUNCTION,             &Parser::parse_function},
    {Token::TOKEN_DEF,                &Parser::parse_function},
    {Token::TOKEN_CLASS,               &Parser::parse_class},
    {Token::TOKEN_SELF,                &Parser::parse_identifier},
    {Token::TOKEN_TRY,                 &Parser::parse_throw},
    {Token::TOKEN_THROW,               &Parser::parse_throw},
};

std::map<Token::Type, Parser::infix_parse_fn> Parser::m_infix_parse_fns = {
	{Token::TOKEN_PLUS,                 &Parser::parse_infix},
	{Token::TOKEN_MINUS,                &Parser::parse_infix},
	{Token::TOKEN_SLASH,                &Parser::parse_infix},
	{Token::TOKEN_ASTERISK,             &Parser::parse_infix},
    {Token::TOKEN_MODULO,               &Parser::parse_infix},
    {Token::TOKEN_BIT_AND,              &Parser::parse_infix},
    {Token::TOKEN_BIT_OR,               &Parser::parse_infix},
    {Token::TOKEN_BIT_XOR,              &Parser::parse_infix},
    {Token::TOKEN_BIT_LSHIFT,           &Parser::parse_infix},
    {Token::TOKEN_BIT_RSHIFT,           &Parser::parse_infix},
    {Token::TOKEN_EQ,                   &Parser::parse_infix},
    {Token::TOKEN_NE,                   &Parser::parse_infix},
    {Token::TOKEN_LT,                   &Parser::parse_infix},
    {Token::TOKEN_GT,                   &Parser::parse_infix},
    {Token::TOKEN_LE,                   &Parser::parse_infix},
    {Token::TOKEN_GE,                   &Parser::parse_infix},
    {Token::TOKEN_AND,                  &Parser::parse_infix},
    {Token::TOKEN_OR,                   &Parser::parse_infix},
    {Token::TOKEN_ASSIGN,               &Parser::parse_assign},
    {Token::TOKEN_PLUS_ASSIGN,          &Parser::parse_compound},
    {Token::TOKEN_MINUS_ASSIGN,         &Parser::parse_compound},
    {Token::TOKEN_SLASH_ASSIGN,         &Parser::parse_compound},
    {Token::TOKEN_ASTERISK_ASSIGN,      &Parser::parse_compound},
    {Token::TOKEN_MODULO_ASSIGN,        &Parser::parse_compound},
    {Token::TOKEN_BIT_AND_ASSIGN,       &Parser::parse_compound},
    {Token::TOKEN_BIT_OR_ASSIGN,        &Parser::parse_compound},
    {Token::TOKEN_BIT_XOR_ASSIGN,       &Parser::parse_compound},
    {Token::TOKEN_BIT_LSHIFT_ASSIGN,    &Parser::parse_compound},
    {Token::TOKEN_BIT_RSHIFT_ASSIGN,    &Parser::parse_compound},
    {Token::TOKEN_QUESTION,             &Parser::parse_ternary},
    {Token::TOKEN_LBRACKET,             &Parser::parse_index},
    {Token::TOKEN_DOT,                  &Parser::parse_dot},
    {Token::TOKEN_IN,                   &Parser::parse_in},
    {Token::TOKEN_LPAREN,               &Parser::parse_call},
};

std::map<Token::Type, Parser::postfix_parse_fn> Parser::m_postfix_parse_fns = {
    {Token::TOKEN_INCREASE,             &Parser::parse_postfix},
    {Token::TOKEN_DECREASE,             &Parser::parse_postfix},
};

Parser::Parser()
{
}

Parser::Parser(const std::shared_ptr<Lexer> & lexer) : m_lexer(lexer)
{
    // read two tokens, so curr token and peek token are both set
    next_token();
    next_token();
}

Parser::~Parser()
{
}

std::list<string> & Parser::errors()
{
    return m_errors;
}

void Parser::peek_error(Token::Type type)
{
    std::ostringstream oss;
    oss << "expected next token to be " << Token::name(type) << ", got " << m_peek.name() << " instead";
    m_errors.push_back(oss.str());
}

void Parser::next_token()
{
    m_curr = m_peek;
    m_peek = m_lexer->next_token();
}

bool Parser::curr_token_is(Token::Type type)
{
    return m_curr.type() == type;
}

bool Parser::peek_token_is(Token::Type type)
{
    return m_peek.type() == type;
}

bool Parser::expect_peek_token(Token::Type type)
{
    if (peek_token_is(type))
    {
        next_token();
        return true;
    }
    else
    {
        peek_error(type);
        return false;
    }
}

int Parser::curr_token_precedence()
{
    auto it = m_precedences.find(m_curr.type());
    if (it != m_precedences.end())
    {
        return it->second;
    }
    return LOWEST;
}

int Parser::peek_token_precedence()
{
    auto it = m_precedences.find(m_peek.type());
    if (it != m_precedences.end())
    {
        return it->second;
    }
    return LOWEST;
}

void Parser::no_prefix_parse_fn_error(Token::Type type)
{
    std::stringstream oss;
    oss << "no prefix parse function for " << Token::name(type);
    m_errors.push_back(oss.str());
}
