# Pi 语言升级为 Python-like 语言 - 工作任务计划书

## 文档说明

- **项目目标**：将现有的 Pi 语言解释器升级为功能完备、语法兼容 Python 3 的语言实现。
- **基础代码库**：位于 `/home/qiuran/project/compile/pi`，已有词法分析、语法分析、AST、解释执行器 (Evaluator)、编译器与虚拟机 (Compiler+VM)。
- **开发原则**：渐进增强，优先保证核心特性稳定，采用 TDD（测试驱动开发），每个任务都定义明确的测试接口。

## 总体时间线


| 阶段     | 名称                                       | 周数      | 产出                         |
| -------- | ------------------------------------------ | --------- | ---------------------------- |
| 阶段一   | 核心语言特征（类、异常、模块、增强函数）   | 6 周      | 可运行类 Python 基本脚本     |
| 阶段二   | 高级特性（迭代器、生成器、装饰器、推导式） | 5 周      | 支持 Python 风格迭代与语法糖 |
| 阶段三   | 运行时与标准库                             | 4 周      | 常用内置模块，调试工具       |
| 阶段四   | 优化与生态（异步、JIT、包管理选做）        | 3 周      | 性能提升与扩展能力           |
| **合计** |                                            | **18 周** | 完整升级版本                 |

## 详细任务清单

### 阶段一：核心语言特征（W1~W6）

#### 1.1 类与对象系统

- **任务 1.1.1**：AST 扩展，支持 `class` 关键字
  - 产出：`ast/ClassNode` 定义，包含 `name`、`base_class`、`body`（方法列表）。
  - 测试接口：解析 `class Dog: def bark(self): pass` 生成正确 AST。
- **任务 1.1.2**：运行时对象 – `ClassObject` 与 `InstanceObject`
  - 产出：`object/ClassObject`、`object/InstanceObject`，支持实例属性存储（`__dict__`）。
  - 测试接口：`let d = Dog(); d.name = "Buddy"; assert(d.name == "Buddy")`。
- **任务 1.1.3**：方法调用与 `self` 参数
  - 产出：Evaluator 中方法调用时自动插入实例作为第一参数。
  - 测试接口：`d.bark()` 正确调用并访问实例属性。
- **任务 1.1.4**：继承与 `super()`
  - 产出：支持单继承，方法查找沿 MRO；`super()` 返回代理对象。
  - 测试接口：`class Cat(Animal): def speak(self): return super().speak()`。
- **任务 1.1.5**：构造方法 `__init__`
  - 产出：实例化时自动调用 `__init__`，可接收参数。
  - 测试接口：`class Point: fn __init__(self, x, y): self.x = x`。

#### 1.2 异常处理机制

- **任务 1.2.1**：内置异常类与 `raise` 语句
  - 产出：`Exception` 基类及 `RuntimeError`、`TypeError` 等；支持 `raise Exception("msg")`。
  - 测试接口：`try { raise Exception("e") } catch (e) { print(e) }`。
- **任务 1.2.2**：`try/except/else/finally` 语法
  - 产出：AST 节点 `TryNode`，Evaluator 中实现异常捕获与清理。
  - 测试接口：`try { 1/0 } catch ZeroDivisionError { print("zero") } finally { print("done") }`。
- **任务 1.2.3**：异常传播与堆栈信息
  - 产出：异常对象携带 traceback 信息（文件名、行号）。
  - 测试接口：未捕获异常时打印堆栈并退出。

#### 1.3 模块与导入系统

- **任务 1.3.1**：模块对象与缓存
  - 产出：`ModuleObject`，全局 `modules` 缓存表。
  - 测试接口：`import math` 加载 `math.pi` 模块。
- **任务 1.3.2**：`import` 与 `from ... import ...` 语法
  - 产出：解析器支持 `import` 语句；Evaluator 实现模块查找（基于 `PI_PATH` 环境变量）。
  - 测试接口：`from os import path; print(path.join("a","b"))`。
- **任务 1.3.3**：`__name__` 与模块入口
  - 产出：模块执行时 `__name__` 设为模块名，主脚本设为 `"__main__"`。
  - 测试接口：`if __name__ == "__main__": print("main")`。

#### 1.4 增强函数定义

- **任务 1.4.1**：默认参数值
  - 产出：函数定义允许 `def f(a, b=10)`；调用时缺省使用默认值。
  - 测试接口：`f(1)` 中 `b` 为 10。
- **任务 1.4.2**：关键字参数调用
  - 产出：支持 `f(b=2, a=1)` 形式调用。
  - 测试接口：参数按名称匹配。
- **任务 1.4.3**：`*args` 与 `**kwargs`
  - 产出：可变位置参数和关键字参数。
  - 测试接口：`def f(*args, **kw): ...`。
- **任务 1.4.4**：`lambda` 表达式
  - 产出：AST `LambdaNode`，生成匿名函数对象。
  - 测试接口：`let add = lambda x, y: x + y; assert(add(2,3)==5)`。

#### 1.5 内置类型增强

- **任务 1.5.1**：元组类型
  - 产出：`TupleObject`，不可变序列；支持索引、长度、迭代。
  - 测试接口：`let t = (1,2,3); assert(t[1]==2)`。
- **任务 1.5.2**：集合类型
  - 产出：`SetObject`，无序不重复；支持 `{1,2,3}` 字面量。
  - 测试接口：`let s = {1,2,3}; assert(2 in s)`。
- **任务 1.5.3**：字典视图方法
  - 产出：`keys()`、`values()`、`items()` 返回视图对象（可迭代）。
  - 测试接口：`for k, v in d.items(): print(k,v)`。

### 阶段二：高级特性（W7~W11）

#### 2.1 迭代器协议与生成器

- **任务 2.1.1**：`__iter__` 与 `__next__` 协议
  - 产出：`for` 循环通过 `iter(obj)` 获取迭代器，调用 `next()` 取值。
  - 测试接口：自定义类实现 `__iter__` 后可被 `for` 遍历。
- **任务 2.1.2**：内置函数 `iter()`、`next()` 及 `StopIteration` 异常
  - 产出：全局函数。
  - 测试接口：`it = iter([1,2]); assert(next(it)==1)`。
- **任务 2.1.3**：`yield` 关键字与生成器函数
  - 产出：函数体内含 `yield` 时返回 `GeneratorObject`，支持 `__next__` 恢复执行。
  - 测试接口：`fn gen(): yield 1; yield 2; let g=gen(); assert(next(g)==1)`。
- **任务 2.1.4**：生成器表达式
  - 产出：`(x*2 for x in range(5))` 语法支持。
  - 测试接口：`sum(x for x in range(10))`。

#### 2.2 上下文管理器

- **任务 2.2.1**：`with` 语句与 `__enter__/__exit__` 协议
  - 产出：AST `WithNode`；Evaluator 中调用协议方法。
  - 测试接口：`with open("f") as f: data = f.read()`。
- **任务 2.2.2**：内置上下文管理器（如 `open` 文件）
  - 产出：文件对象实现上下文协议。
  - 测试接口：确保文件在 `with` 块结束后自动关闭。

#### 2.3 装饰器

- **任务 2.3.1**：`@deco` 语法支持
  - 产出：解析器识别装饰器，将其转换为 `func = deco(func)` 调用。
  - 测试接口：`@log fn f(): pass`。
- **任务 2.3.2**：标准装饰器 `@staticmethod`、`@classmethod`、`@property`
  - 产出：内置装饰器实现。
  - 测试接口：`@property def size(self): return len(self.data)`。

#### 2.4 推导式

- **任务 2.4.1**：列表推导式
  - 产出：语法 `[expr for var in iterable if cond]`，生成列表。
  - 测试接口：`[x*x for x in range(5)]` → `[0,1,4,9,16]`。
- **任务 2.4.2**：字典与集合推导式
  - 产出：`{k:v for ...}` 和 `{expr for ...}`。
  - 测试接口：`{x: x**2 for x in range(3)}` → `{0:0,1:1,2:4}`。

#### 2.5 语法糖与扩展运算符

- **任务 2.5.1**：多重赋值与解包
  - 产出：`a, b = b, a`；`head, *tail = [1,2,3]`。
  - 测试接口：`let [first, *rest] = [10,20,30]`。
- **任务 2.5.2**：海象运算符 `:=`（可选）
  - 产出：允许在表达式中赋值。
  - 测试接口：`if (n := len(s)) > 10: print(n)`。
- **任务 2.5.3**：f-string 格式化
  - 产出：`f"value = {expr}"` 语法，在编译时转换为字符串连接。
  - 测试接口：`f"sum = {a+b}"`。

### 阶段三：运行时与标准库（W12~W15）

#### 3.1 类型注解（可选，用于工具链）

- **任务 3.1.1**：函数参数/返回值类型注解语法
  - 产出：解析器存储注解到 `__annotations__`，运行时不做检查。
  - 测试接口：`def add(a: int, b: int) -> int: ...`。

#### 3.2 动态特性

- **任务 3.2.1**：`eval()`、`exec()` 函数
  - 产出：在当前环境中执行字符串代码。
  - 测试接口：`eval("2+3")` 返回 5。
- **任务 3.2.2**：属性访问函数 `getattr/setattr/hasattr/delattr`
  - 产出：内置函数，支持对象属性操作。
  - 测试接口：`setattr(obj, "name", "value")`。

#### 3.3 标准库核心模块

- **任务 3.3.1**：文件 I/O – `open` 函数，文件对象方法（read/write/close）
  - 测试接口：`let f = open("test.txt", "w"); f.write("hello"); f.close()`。
- **任务 3.3.2**：`os` 模块（路径操作、环境变量、进程）
  - 测试接口：`os.path.join("a","b")` 返回 `a/b`。
- **任务 3.3.3**：`math` 模块（常用数学函数）
  - 测试接口：`math.sqrt(4)` → 2.0。
- **任务 3.3.4**：`random` 模块（随机数）
  - 测试接口：`random.randint(1,10)`。
- **任务 3.3.5**：`json` 模块（利用现有 json 目录实现 dump/load）
  - 测试接口：`json.dumps({"a":1})` → `'{"a":1}'`。
- **任务 3.3.6**：`sys` 模块（argv, exit, path）
  - 测试接口：`sys.argv[0]` 返回脚本名。

#### 3.4 调试与错误处理增强

- **任务 3.4.1**：`assert` 语句
  - 产出：若条件为假则抛出 `AssertionError`。
  - 测试接口：`assert 1==2` 触发异常。
- **任务 3.4.2**：简单调试器（断点、步进）
  - 产出：`breakpoint()` 函数，交互式调试命令。
  - 测试接口：在代码中调用 `breakpoint()` 进入调试模式。

### 阶段四：优化与生态扩展（W16~W18，可选）

- **任务 4.1**：将新特性移植到 Compiler+VM
  - 保证字节码执行效率，编写性能测试。
- **任务 4.2**：JIT 编译（基于 LLVM 或简单汇编生成）
  - 仅热点函数编译，提升数值计算性能。
- **任务 4.3**：异步 I/O（`async`/`await`）
  - 实现协程与事件循环。
- **任务 4.4**：C 扩展接口（FFI）
  - 允许加载 `.so` 动态库调用 C 函数。
- **任务 4.5**：包管理工具 `pip` 类似物
  - 从远程仓库安装第三方包。

---

## 测试接口规范

为确保每个任务可验证，定义统一的测试接口：

### 1. 单元测试框架

在项目根目录下建立 `tests/` 目录，使用简单的断言运行脚本。例如：

```pi
// tests/test_assert.pi
assert(1 == 1);
assert(type([]) == "LIST");
print("PASS");
```

通过 `./eval_repl < tests/test_assert.pi` 执行并检查输出。

### 2. 测试接口函数

提供以下内置函数用于测试：

- `assert(cond, msg="")` – 若 cond 为假则抛出异常。
- `assert_equal(actual, expected)` – 比较值，不等则失败。
- `assert_raises(exception_type, callable, *args)` – 检查是否抛出特定异常。
- `test_run(name, fn)` – 注册测试用例。

### 3. 持续集成钩子

建议使用 `make test` 目标，自动运行所有 `tests/test_*.pi` 脚本并汇总结果。

### 4. 特性验证示例（阶段一至三的测试用例）

以下为每个主要特性的测试接口示例，可直接作为验收依据。

#### 类测试

```pi
class Animal:
    fn __init__(self, name):
        self.name = name
    fn speak(self):
        return "sound"

class Dog(Animal):
    fn speak(self):
        return super().speak() + " bark"

let d = Dog("Buddy")
assert(d.name == "Buddy")
assert(d.speak() == "sound bark")
```

#### 异常测试

```pi
try:
    let x = 1 / 0
catch ZeroDivisionError as e:
    assert(str(e) == "division by zero")
else:
    assert(false)
finally:
    print("clean")
```

#### 模块导入测试

```pi
// 文件 math.pi 内容：
let PI = 3.14

// 主测试文件：
import math
assert(math.PI == 3.14)
```

#### 生成器测试

```pi
fn fibonacci():
    let a, b = 0, 1
    while true:
        yield a
        a, b = b, a + b

let fib = fibonacci()
assert(next(fib) == 0)
assert(next(fib) == 1)
assert(next(fib) == 1)
assert(next(fib) == 2)
```

#### 推导式测试

```pi
let squares = [x*x for x in range(5)]
assert(squares == [0,1,4,9,16])

let even_squares = {x: x*x for x in range(5) if x % 2 == 0}
assert(even_squares == {0:0, 2:4, 4:16})
```

#### 上下文管理器测试

```pi
with open("temp.txt", "w") as f:
    f.write("hello")

let content = ""
with open("temp.txt", "r") as f:
    content = f.read()
assert(content == "hello")
```

### 5. 回归测试套件

保留原 Pi 语言的所有测试（位于 `tests/pi_original/`），确保升级后原有功能不被破坏。

### 6. 性能测试基准

使用以下脚本测量关键操作性能（单位：毫秒）：

```pi
let start = time.now()
for let i = 0; i < 1000000; i++:
    let x = i * i
let elapsed = time.now() - start
print("Time: ", elapsed)
```

记录各阶段性能变化，作为优化的依据。

---

## 任务看板建议

使用 Git Issues 或 Trello 管理任务，每个任务包含：

- **标题**：如 `[阶段1] 实现类与对象系统`
- **描述**：任务内容、产出、测试接口
- **验收标准**：对应的测试用例通过
- **依赖**：前置任务
- **工时估算**：例如 0.5d, 1d

## 文档维护

本 `tasks.md` 随项目进展更新，每完成一个任务在清单前打勾 `[x]`。同时更新 `设计文档.md` 和 `使用手册.md` 中对应章节。

---

**批准与版本**

- 版本：1.0
- 制定日期：2026-05-21
- 负责人：项目架构组

# Pi 语言升级为 Python-like 语言 - 工作任务计划书

## 文档说明

- **项目目标**：将现有的 Pi 语言解释器升级为功能完备、语法兼容 Python 3 的语言实现。
- **基础代码库**：位于 `/home/qiuran/project/compile/pi`，已有词法分析、语法分析、AST、解释执行器 (Evaluator)、编译器与虚拟机 (Compiler+VM)。
- **开发原则**：渐进增强，优先保证核心特性稳定，采用 TDD（测试驱动开发），每个任务都定义明确的测试接口。

## 总体时间线


| 阶段     | 名称                                       | 周数      | 产出                         |
| -------- | ------------------------------------------ | --------- | ---------------------------- |
| 阶段一   | 核心语言特征（类、异常、模块、增强函数）   | 6 周      | 可运行类 Python 基本脚本     |
| 阶段二   | 高级特性（迭代器、生成器、装饰器、推导式） | 5 周      | 支持 Python 风格迭代与语法糖 |
| 阶段三   | 运行时与标准库                             | 4 周      | 常用内置模块，调试工具       |
| 阶段四   | 优化与生态（异步、JIT、包管理选做）        | 3 周      | 性能提升与扩展能力           |
| **合计** |                                            | **18 周** | 完整升级版本                 |

## 详细任务清单

### 阶段一：核心语言特征（W1~W6）

#### 1.1 类与对象系统

- **任务 1.1.1**：AST 扩展，支持 `class` 关键字
  - 产出：`ast/ClassNode` 定义，包含 `name`、`base_class`、`body`（方法列表）。
  - 测试接口：解析 `class Dog: def bark(self): pass` 生成正确 AST。
- **任务 1.1.2**：运行时对象 – `ClassObject` 与 `InstanceObject`
  - 产出：`object/ClassObject`、`object/InstanceObject`，支持实例属性存储（`__dict__`）。
  - 测试接口：`let d = Dog(); d.name = "Buddy"; assert(d.name == "Buddy")`。
- **任务 1.1.3**：方法调用与 `self` 参数
  - 产出：Evaluator 中方法调用时自动插入实例作为第一参数。
  - 测试接口：`d.bark()` 正确调用并访问实例属性。
- **任务 1.1.4**：继承与 `super()`
  - 产出：支持单继承，方法查找沿 MRO；`super()` 返回代理对象。
  - 测试接口：`class Cat(Animal): def speak(self): return super().speak()`。
- **任务 1.1.5**：构造方法 `__init__`
  - 产出：实例化时自动调用 `__init__`，可接收参数。
  - 测试接口：`class Point: fn __init__(self, x, y): self.x = x`。

#### 1.2 异常处理机制

- **任务 1.2.1**：内置异常类与 `raise` 语句
  - 产出：`Exception` 基类及 `RuntimeError`、`TypeError` 等；支持 `raise Exception("msg")`。
  - 测试接口：`try { raise Exception("e") } catch (e) { print(e) }`。
- **任务 1.2.2**：`try/except/else/finally` 语法
  - 产出：AST 节点 `TryNode`，Evaluator 中实现异常捕获与清理。
  - 测试接口：`try { 1/0 } catch ZeroDivisionError { print("zero") } finally { print("done") }`。
- **任务 1.2.3**：异常传播与堆栈信息
  - 产出：异常对象携带 traceback 信息（文件名、行号）。
  - 测试接口：未捕获异常时打印堆栈并退出。

#### 1.3 模块与导入系统

- **任务 1.3.1**：模块对象与缓存
  - 产出：`ModuleObject`，全局 `modules` 缓存表。
  - 测试接口：`import math` 加载 `math.pi` 模块。
- **任务 1.3.2**：`import` 与 `from ... import ...` 语法
  - 产出：解析器支持 `import` 语句；Evaluator 实现模块查找（基于 `PI_PATH` 环境变量）。
  - 测试接口：`from os import path; print(path.join("a","b"))`。
- **任务 1.3.3**：`__name__` 与模块入口
  - 产出：模块执行时 `__name__` 设为模块名，主脚本设为 `"__main__"`。
  - 测试接口：`if __name__ == "__main__": print("main")`。

#### 1.4 增强函数定义

- **任务 1.4.1**：默认参数值
  - 产出：函数定义允许 `def f(a, b=10)`；调用时缺省使用默认值。
  - 测试接口：`f(1)` 中 `b` 为 10。
- **任务 1.4.2**：关键字参数调用
  - 产出：支持 `f(b=2, a=1)` 形式调用。
  - 测试接口：参数按名称匹配。
- **任务 1.4.3**：`*args` 与 `**kwargs`
  - 产出：可变位置参数和关键字参数。
  - 测试接口：`def f(*args, **kw): ...`。
- **任务 1.4.4**：`lambda` 表达式
  - 产出：AST `LambdaNode`，生成匿名函数对象。
  - 测试接口：`let add = lambda x, y: x + y; assert(add(2,3)==5)`。

#### 1.5 内置类型增强

- **任务 1.5.1**：元组类型
  - 产出：`TupleObject`，不可变序列；支持索引、长度、迭代。
  - 测试接口：`let t = (1,2,3); assert(t[1]==2)`。
- **任务 1.5.2**：集合类型
  - 产出：`SetObject`，无序不重复；支持 `{1,2,3}` 字面量。
  - 测试接口：`let s = {1,2,3}; assert(2 in s)`。
- **任务 1.5.3**：字典视图方法
  - 产出：`keys()`、`values()`、`items()` 返回视图对象（可迭代）。
  - 测试接口：`for k, v in d.items(): print(k,v)`。

### 阶段二：高级特性（W7~W11）

#### 2.1 迭代器协议与生成器

- **任务 2.1.1**：`__iter__` 与 `__next__` 协议
  - 产出：`for` 循环通过 `iter(obj)` 获取迭代器，调用 `next()` 取值。
  - 测试接口：自定义类实现 `__iter__` 后可被 `for` 遍历。
- **任务 2.1.2**：内置函数 `iter()`、`next()` 及 `StopIteration` 异常
  - 产出：全局函数。
  - 测试接口：`it = iter([1,2]); assert(next(it)==1)`。
- **任务 2.1.3**：`yield` 关键字与生成器函数
  - 产出：函数体内含 `yield` 时返回 `GeneratorObject`，支持 `__next__` 恢复执行。
  - 测试接口：`fn gen(): yield 1; yield 2; let g=gen(); assert(next(g)==1)`。
- **任务 2.1.4**：生成器表达式
  - 产出：`(x*2 for x in range(5))` 语法支持。
  - 测试接口：`sum(x for x in range(10))`。

#### 2.2 上下文管理器

- **任务 2.2.1**：`with` 语句与 `__enter__/__exit__` 协议
  - 产出：AST `WithNode`；Evaluator 中调用协议方法。
  - 测试接口：`with open("f") as f: data = f.read()`。
- **任务 2.2.2**：内置上下文管理器（如 `open` 文件）
  - 产出：文件对象实现上下文协议。
  - 测试接口：确保文件在 `with` 块结束后自动关闭。

#### 2.3 装饰器

- **任务 2.3.1**：`@deco` 语法支持
  - 产出：解析器识别装饰器，将其转换为 `func = deco(func)` 调用。
  - 测试接口：`@log fn f(): pass`。
- **任务 2.3.2**：标准装饰器 `@staticmethod`、`@classmethod`、`@property`
  - 产出：内置装饰器实现。
  - 测试接口：`@property def size(self): return len(self.data)`。

#### 2.4 推导式

- **任务 2.4.1**：列表推导式
  - 产出：语法 `[expr for var in iterable if cond]`，生成列表。
  - 测试接口：`[x*x for x in range(5)]` → `[0,1,4,9,16]`。
- **任务 2.4.2**：字典与集合推导式
  - 产出：`{k:v for ...}` 和 `{expr for ...}`。
  - 测试接口：`{x: x**2 for x in range(3)}` → `{0:0,1:1,2:4}`。

#### 2.5 语法糖与扩展运算符

- **任务 2.5.1**：多重赋值与解包
  - 产出：`a, b = b, a`；`head, *tail = [1,2,3]`。
  - 测试接口：`let [first, *rest] = [10,20,30]`。
- **任务 2.5.2**：海象运算符 `:=`（可选）
  - 产出：允许在表达式中赋值。
  - 测试接口：`if (n := len(s)) > 10: print(n)`。
- **任务 2.5.3**：f-string 格式化
  - 产出：`f"value = {expr}"` 语法，在编译时转换为字符串连接。
  - 测试接口：`f"sum = {a+b}"`。

### 阶段三：运行时与标准库（W12~W15）

#### 3.1 类型注解（可选，用于工具链）

- **任务 3.1.1**：函数参数/返回值类型注解语法
  - 产出：解析器存储注解到 `__annotations__`，运行时不做检查。
  - 测试接口：`def add(a: int, b: int) -> int: ...`。

#### 3.2 动态特性

- **任务 3.2.1**：`eval()`、`exec()` 函数
  - 产出：在当前环境中执行字符串代码。
  - 测试接口：`eval("2+3")` 返回 5。
- **任务 3.2.2**：属性访问函数 `getattr/setattr/hasattr/delattr`
  - 产出：内置函数，支持对象属性操作。
  - 测试接口：`setattr(obj, "name", "value")`。

#### 3.3 标准库核心模块

- **任务 3.3.1**：文件 I/O – `open` 函数，文件对象方法（read/write/close）
  - 测试接口：`let f = open("test.txt", "w"); f.write("hello"); f.close()`。
- **任务 3.3.2**：`os` 模块（路径操作、环境变量、进程）
  - 测试接口：`os.path.join("a","b")` 返回 `a/b`。
- **任务 3.3.3**：`math` 模块（常用数学函数）
  - 测试接口：`math.sqrt(4)` → 2.0。
- **任务 3.3.4**：`random` 模块（随机数）
  - 测试接口：`random.randint(1,10)`。
- **任务 3.3.5**：`json` 模块（利用现有 json 目录实现 dump/load）
  - 测试接口：`json.dumps({"a":1})` → `'{"a":1}'`。
- **任务 3.3.6**：`sys` 模块（argv, exit, path）
  - 测试接口：`sys.argv[0]` 返回脚本名。

#### 3.4 调试与错误处理增强

- **任务 3.4.1**：`assert` 语句
  - 产出：若条件为假则抛出 `AssertionError`。
  - 测试接口：`assert 1==2` 触发异常。
- **任务 3.4.2**：简单调试器（断点、步进）
  - 产出：`breakpoint()` 函数，交互式调试命令。
  - 测试接口：在代码中调用 `breakpoint()` 进入调试模式。

### 阶段四：优化与生态扩展（W16~W18，可选）

- **任务 4.1**：将新特性移植到 Compiler+VM
  - 保证字节码执行效率，编写性能测试。
- **任务 4.2**：JIT 编译（基于 LLVM 或简单汇编生成）
  - 仅热点函数编译，提升数值计算性能。
- **任务 4.3**：异步 I/O（`async`/`await`）
  - 实现协程与事件循环。
- **任务 4.4**：C 扩展接口（FFI）
  - 允许加载 `.so` 动态库调用 C 函数。
- **任务 4.5**：包管理工具 `pip` 类似物
  - 从远程仓库安装第三方包。

---

## 测试接口规范

为确保每个任务可验证，定义统一的测试接口：

### 1. 单元测试框架

在项目根目录下建立 `tests/` 目录，使用简单的断言运行脚本。例如：

```pi
// tests/test_assert.pi
assert(1 == 1);
assert(type([]) == "LIST");
print("PASS");
```

通过 `./eval_repl < tests/test_assert.pi` 执行并检查输出。

### 2. 测试接口函数

提供以下内置函数用于测试：

- `assert(cond, msg="")` – 若 cond 为假则抛出异常。
- `assert_equal(actual, expected)` – 比较值，不等则失败。
- `assert_raises(exception_type, callable, *args)` – 检查是否抛出特定异常。
- `test_run(name, fn)` – 注册测试用例。

### 3. 持续集成钩子

建议使用 `make test` 目标，自动运行所有 `tests/test_*.pi` 脚本并汇总结果。

### 4. 特性验证示例（阶段一至三的测试用例）

以下为每个主要特性的测试接口示例，可直接作为验收依据。

#### 类测试

```pi
class Animal:
    fn __init__(self, name):
        self.name = name
    fn speak(self):
        return "sound"

class Dog(Animal):
    fn speak(self):
        return super().speak() + " bark"

let d = Dog("Buddy")
assert(d.name == "Buddy")
assert(d.speak() == "sound bark")
```

#### 异常测试

```pi
try:
    let x = 1 / 0
catch ZeroDivisionError as e:
    assert(str(e) == "division by zero")
else:
    assert(false)
finally:
    print("clean")
```

#### 模块导入测试

```pi
// 文件 math.pi 内容：
let PI = 3.14

// 主测试文件：
import math
assert(math.PI == 3.14)
```

#### 生成器测试

```pi
fn fibonacci():
    let a, b = 0, 1
    while true:
        yield a
        a, b = b, a + b

let fib = fibonacci()
assert(next(fib) == 0)
assert(next(fib) == 1)
assert(next(fib) == 1)
assert(next(fib) == 2)
```

#### 推导式测试

```pi
let squares = [x*x for x in range(5)]
assert(squares == [0,1,4,9,16])

let even_squares = {x: x*x for x in range(5) if x % 2 == 0}
assert(even_squares == {0:0, 2:4, 4:16})
```

#### 上下文管理器测试

```pi
with open("temp.txt", "w") as f:
    f.write("hello")

let content = ""
with open("temp.txt", "r") as f:
    content = f.read()
assert(content == "hello")
```

### 5. 回归测试套件

保留原 Pi 语言的所有测试（位于 `tests/pi_original/`），确保升级后原有功能不被破坏。

### 6. 性能测试基准

使用以下脚本测量关键操作性能（单位：毫秒）：

```pi
let start = time.now()
for let i = 0; i < 1000000; i++:
    let x = i * i
let elapsed = time.now() - start
print("Time: ", elapsed)
```

记录各阶段性能变化，作为优化的依据。

---

## 任务看板建议

使用 Git Issues 或 Trello 管理任务，每个任务包含：

- **标题**：如 `[阶段1] 实现类与对象系统`
- **描述**：任务内容、产出、测试接口
- **验收标准**：对应的测试用例通过
- **依赖**：前置任务
- **工时估算**：例如 0.5d, 1d

## 文档维护

本 `tasks.md` 随项目进展更新，每完成一个任务在清单前打勾 `[x]`。同时更新 `设计文档.md` 和 `使用手册.md` 中对应章节。

---

**批准与版本**

- 版本：1.0
- 制定日期：2026-05-21
- 负责人：项目架构组
