# Stack-Based Calculator

A command-line calculator for CSC 280. It converts an infix expression to postfix
with a character stack, then evaluates the postfix with a numeric stack.

## Supported input

- Numbers: multi-digit and decimal (`300`, `3.2`)
- Operators: `+  -  *  /  %  ^`   (precedence: `^`, then `* / %`, then `+ -`)
- Parentheses: `( )`

Invalid input (unmatched parentheses, unknown characters) is reported instead of evaluated.

## Requirements

- C++23 compiler (GCC 14+, Clang 18+, or recent MSVC / Apple Clang)
- CMake 3.20+
- Internet access on the first build (downloads the doctest test library)

## Build and run

    cmake -S . -B build
    cmake --build build
    ./build/cli/calculator          (Windows: build\cli\Debug\calculator.exe)

Type an infix expression, e.g. `(3.2+2.2)*(7.5/2.5)`, or `quit` to exit.

## Tests

    ctest --test-dir build --output-on-failure

Tests use [doctest](https://github.com/doctest/doctest) (MIT license), fetched by CMake.

## Project layout

    core/   stacks, infix-to-postfix converter, postfix evaluator (library)
    cli/    command-line program
    tests/  unit tests

## How it works

1. Shunting-yard: operators go on a `CharacterStack`; output is a postfix string.
2. The evaluator pushes numbers on a `DoubleStack` and applies each operator to the top two.

## Team

(who worked on what)
