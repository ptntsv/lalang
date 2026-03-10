# La to C++ Translator

It's a translator from source code written in La into executable C++ code built for learning purposes. La is a strict, statically-typed subset of the Scala 3.4 (i hope)

## Features

The translator supports the following language features:

* **Primitive Types:** Support for `Long`, `Int`, `Float`, `Double`, `Boolean`, and `Unit`.
* **Complex Types:** First-class support for pairs (`Tuple2`), triplets (`Tuple3`), and functional types (`T => U`).
* **Variable & Function Definitions:** Immutable values (`val`), mutable variables (`var`), and methods (`def`).
* **Expressions & Control Flow:** Code blocks `{}`, assignments `=`, arithmetic operations (`+`, `-`, `*`, `/`), boolean comparisons, and `if/else` branching.
* **Functional Concepts:** Lambdas, first-class method invocation, and built-in tuple operations (`first(e)`, `second(e)`, `third(e)`).
* **Strict Scoping:** Implements lexical scoping rules across global, method, block, and anonymous function levels, preventing invalid entity redefinition while allowing variable shadowing from outer scopes.

## Architecture

The translation process operates through the following pipeline:

1. **Lexical & Syntax Analysis:** The compiler parses `.la` source files and outputs an AST, which can be serialized into a JSON.
2. **Semantic Analysis:** The semantic analyzer traverses the AST to enforce language rules (type consistency, valid scope resolution, no redefinitions, no mutations on immutable values).
3. **C++ Code Generation:** Validated ASTs are translated into compilable C++ source code.

## Usage & Entry Point

To compile and run a La program, your source code must define a standard entry point. The compiler looks for a main method matching the following signature, where `arg` represents the first command-line argument passed to the executable:

```scala
def main(arg: Int): Int
```
## Testing Environment

The repository includes bash testing suite located in the tests/ directory.
You can execute specific test suites using the provided runner:

```bash
./run-tests [command]
```

Available test commands:

`parsing`: Validates the lexer and AST generation.

`semantic-analysis`: Type-checker, scope resolution.

`translation`: Tests C++ generation for the base language (excluding tuples and lambdas).

`advanced-translation`: Tests C++ generation for all advanced language features.
