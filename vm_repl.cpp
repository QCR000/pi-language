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
    std::cout << "Welcome to Pi Programming Language!" << std::endl;

    const string & prompt = "<<";

    std::shared_ptr<SymbolTable> symbol_table(new SymbolTable());
    // init builtin functions
    auto & builtins = object::Builtin::m_builtins;
    for (int i = 0; i < builtins.size(); i++)
    {
        symbol_table->define_builtin(builtins[i], i);
    }

    std::vector<std::shared_ptr<Object>> globals;
    globals.resize(MAX_GLOBAL_SIZE);

    while (true)
    {
        try
        {
            std::cout << prompt;
            string text;
            std::getline(std::cin, text);
            if (text.empty())
            {
                continue;
            }
            std::shared_ptr<Lexer> lexer(new Lexer(text.c_str(), (int)text.size()));
            std::shared_ptr<Parser> parser(new Parser(lexer));
            auto program = parser->parse_program();
            auto errors = parser->errors();
            if (!errors.empty())
            {
                for (auto & error : errors)
                {
                    std::cout << error << std::endl;
                }
                continue;
            }

            std::shared_ptr<Compiler> compiler(new Compiler(symbol_table));
            compiler->compile(program);

            std::shared_ptr<VM> vm(new VM());
            vm->m_globals.swap(globals);
            vm->m_constants.swap(compiler->m_constants);
            vm->m_frame->m_cl->m_instructions.swap(compiler->m_scope->m_instructions);
            vm->run();

            globals.swap(vm->m_globals);

            auto obj = vm->last_pop();
            if (obj->type() != Object::OBJECT_NULL)
            {
                std::cout << obj->str() << std::endl;
            }
        }
        catch (std::exception & e)
        {
            std::cout << e.what() << std::endl;
        }
    }
    return 0;
}