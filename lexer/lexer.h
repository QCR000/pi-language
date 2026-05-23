#pragma once

#include <iostream>
#include <memory>
#include <fstream>
#include <ostream>
#include <string>
using std::string;

#include <token/token.h>
using namespace pi::token;

namespace pi
{
    namespace lexer
    {
        class Lexer
        {
        public:
            Lexer();
            Lexer(const string & file);
            Lexer(const char * buf, int len);
            ~Lexer() = default;

            Token next_token();

        private:
            Token new_token(Token::Type type, const string & literal);
            void read_char();
            char peek_char();
            void unread_char();
            bool is_digit(char ch);
            bool is_letter(char ch);
            string read_number();
            string read_identifier();
            string read_single_quote_string();
            string read_double_quote_string();
            void skip_white_space();
            void skip_single_line_comment();
            void skip_multi_line_comment();

        private:
            string      m_input;
            char        m_ch;
            int         m_pos;
            int         m_next_pos;
            int         m_line;
            int         m_column;
        };
    }
}
