#include <iostream>
#include <fstream>
#include <sstream>

#include <lexer/lexer.h>
using namespace pi::lexer;

#include <parser/parser.h>
using namespace pi::parser;

#include <evaluator/evaluator.h>
using namespace pi::evaluator;

std::string read_file(const std::string & path)
{
    std::ifstream file(path);
    if (!file.is_open())
    {
        std::cerr << "file not found: " << path << std::endl;
        exit(1);
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

int main(int argc, char * argv[])
{
    std::string file_path = argc > 1 ? argv[1] : "./../code.pi";
    std::string source = read_file(file_path);
    std::shared_ptr<Lexer> lexer(new Lexer(source.c_str(), source.length()));
    std::shared_ptr<Parser> parser(new Parser(lexer));
    auto program = parser->parse_program();
    auto errors = parser->errors();
    if (!errors.empty())
    {
        for (auto & error : errors)
        {
            std::cout << error << std::endl;
        }
        return -1;
    }
    std::shared_ptr<Environment> env(new Environment());
    std::shared_ptr<Evaluator> evaluator(new Evaluator());
    auto obj = evaluator->eval(program, env.get());
    if (obj)
    {
        if (obj->type() != Object::OBJECT_NULL)
        {
            std::cout << obj->str() << std::endl;
        }
    }
    return 0;
}