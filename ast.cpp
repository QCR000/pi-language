#include <iostream>

#include <lexer/lexer.h>
using namespace pi::lexer;

#include <parser/parser.h>
using namespace pi::parser;

int main()
{
    std::shared_ptr<Lexer> lexer(new Lexer("./../code.pi"));
    std::shared_ptr<Parser> parser(new Parser(lexer));
    auto program = parser->parse_program();

    Json json = program->json();
    std::ofstream ofs("./../ast.json");
    ofs << json.str();
    ofs.close();
    return 0;
}