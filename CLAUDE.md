# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Build Commands

```bash
cd /home/qiuran/project/compile/pi
mkdir -p build && cd build
cmake ..
cmake --build .
```

## Run Programs

```bash
./build/eval <file.pi>          # Tree-walking interpreter
./build/eval_repl               # REPL mode
./build/compiler <file.pi>      # Compiler mode
./build/vm <file.pi>            # Bytecode VM
./build/vm_repl                 # VM REPL
./build/ast <file.pi>           # Print AST
./build/token <file.pi>         # Print tokens
```

## Architecture

This is a **tree-walking interpreter** for the Pi language (a Python-like language being developed incrementally).

### Two Execution Paths

1. **Interpreter (eval)**: Lexer → Parser → Evaluator — walks the AST directly. This is the main path, fully featured.
2. **Bytecode VM (vm)**: Lexer → Parser → Compiler → VM — compiles AST to bytecode and runs on a stack VM. Some features are not yet ported here.

### Pipeline (Interpreter)

```
Source Code
    ↓
Lexer (lexer/lexer.cpp)       — tokenizes input into Token stream
    ↓
Parser (parser/parser.cpp)     — recursive descent parser, builds AST
    ↓
Evaluator (evaluator/evaluator.cpp) — walks AST, produces Object results
    ↓
Object (object/object.h)       — runtime value types (Integer, String, Function, etc.)
```

### Key Modules

| Module | Purpose |
|--------|---------|
| `lexer/` | Tokenizer — converts source to token stream |
| `parser/` | Recursive-descent parser — builds AST |
| `ast/` | AST node definitions (Expression, Statement, etc.) |
| `evaluator/` | Tree-walking evaluator — interprets AST nodes |
| `object/` | Runtime object types — Integer, String, Array, Function, Class, etc. |
| `vm/` | Bytecode VM — stack-based virtual machine |
| `token/` | Token type definitions |

### Parser Architecture

The parser uses three function-pointer dispatch tables:

- **`m_prefix_parse_fns`** — prefix operators/starting tokens (identifiers, literals, parentheses, etc.)
- **`m_infix_parse_fns`** — infix operators (binary expressions like `+`, `-`, function calls, etc.)
- **`m_postfix_parse_fns`** — postfix operators (array index access via `[`)

Expression parsing follows Pratt parsing (operator precedence parsing):
`parse_expression(int precedence)` — parse the lowest-precedence expression starting from the current token.

### Evaluator Architecture

Each AST node type has a corresponding `eval_<nodetype>` method in the evaluator. The evaluator pattern:
1. Recursively eval sub-expressions
2. Apply the operation
3. Return an `Object`

### Object Types

Runtime values in `object/object.h`:
- `OBJECT_INTEGER`, `OBJECT_FLOAT`, `OBJECT_STRING`, `OBJECT_BOOL`, `OBJECT_NULL`
- `OBJECT_ARRAY`, `OBJECT_HASH`
- `OBJECT_FUNCTION`, `OBJECT_BUILTIN`, `OBJECT_CLASS`, `OBJECT_INSTANCE`
- `OBJECT_RETURN`, `OBJECT_ERROR`, `OBJECT_BREAK`, `OBJECT_CONTINUE`

### Function Parameter Parsing

`parse_function_parameters` in `parser/function.cpp` advances `m_curr` directly (not through `expect_peek_token`) to consume the opening parenthesis before processing the first parameter. This is different from most other parse functions.

## Project Status

See `tasks_new.md` for the full development roadmap. Current focus is on enhancing functions (default parameters done), with modules, tuples, sets, iterators, and other Python-like features planned.

## Notable Files

- `test_class.pi` — class system test file
- `设计文档.md` — design documentation in Chinese
- `使用手册.md` — user manual in Chinese