#include <iostream>

#include <lexer/lexer.h>
using namespace pi::lexer;

int main()
{
    std::shared_ptr<Lexer> lexer(new Lexer("./../code.pi"));
    Json tokens;
    while (true)
    {
        Token token = lexer->next_token();
//        token.show();
        tokens.append(token.json());
        if (token.type() == Token::TOKEN_EOF)
        {
            break;
        }
    }

    Json json;
    json["tokens"] = tokens;

    std::ofstream ofs("./../token.json");
    ofs << json.str();
    ofs.close();
    return 0;
}