#include <iostream>

#include <lexer/lexer.h>
using namespace pi::lexer;

#include <parser/parser.h>
using namespace pi::parser;

#include <compiler/compiler.h>
using namespace pi::compiler;

#include <vm/vm.h>
using namespace pi::vm;

int main()
{
    try
    {
        std::shared_ptr<Lexer> lexer(new Lexer("./../code.pi"));
        std::shared_ptr<Parser> parser(new Parser(lexer));
        auto program = parser->parse_program();

        std::shared_ptr<SymbolTable> symbol_table(new SymbolTable());
        // init builtin functions
        auto & builtins = object::Builtin::m_builtins;
        for (int i = 0; i < builtins.size(); i++)
        {
            symbol_table->define_builtin(builtins[i], i);
        }

        std::shared_ptr<Compiler> compiler(new Compiler(symbol_table));
        compiler->compile(program);
        compiler->show();
    }
    catch (std::exception & e)
    {
        std::cout << e.what() << std::endl;
    }
    return 0;
}