#include <compiler/compiler.h>
using namespace pi::compiler;

void Compiler::compile_null(const std::shared_ptr<ast::Node> & node)
{
    emit(Code::OP_NULL);
}