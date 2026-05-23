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
        auto errors = parser->errors();

        std::shared_ptr<SymbolTable> symbol_table(new SymbolTable());

        // init builtin functions
        auto & builtins = object::Builtin::m_builtins;
        for (int i = 0; i < builtins.size(); i++)
        {
            symbol_table->define_builtin(builtins[i], i);
        }

        std::shared_ptr<Compiler> compiler(new Compiler(symbol_table));
        compiler->compile(program);
//        compiler->show();

        std::vector<std::shared_ptr<Object>> globals;
        globals.resize(MAX_GLOBAL_SIZE);

        std::shared_ptr<VM> vm(new VM());
        vm->m_globals.swap(globals);
        vm->m_constants.swap(compiler->m_constants);
        vm->m_frame->m_cl->m_instructions.swap(compiler->m_scope->m_instructions);
        vm->run();
//        auto obj = vm->last_pop();
//        std::cout << obj->str() << std::endl;
    }
    catch (std::exception & e)
    {
        std::cout << e.what() << std::endl;
    }
    return 0;
}