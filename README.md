# Stack-Based Calculator

A calculator for CSC 280 with a command-line and a graphical interface. It converts an infix expression to postfix
with a character stack, then evaluates the postfix with a numeric stack.

## Supported input

- Numbers: multi-digit and decimal (`300`, `3.2`)
- Operators: `+  -  *  /  %  ^`   (precedence: `^`, then `* / %`, then `+ -`)
- Parentheses: `( )`
- Negative numbers are not supported: `-` is only a binary operator, so write `0-5` instead of `-5`
  and `2*(0-3)` instead of `2*-3`.

Invalid input (unmatched parentheses, unknown characters) is reported instead of evaluated.

## Requirements

- C++23 compiler (GCC 14+, Clang 18+, or recent MSVC / Apple Clang)
- CMake 3.20+
- Internet access on the first build (downloads the doctest test library and wxWidgets)
- macOS, Windows, or Linux (the GUI uses wxWidgets; on Linux it also needs GTK 3 development files)

## Build and run

    cmake -S . -B build
    cmake --build build
    ./build/cli/calculator   
    (Windows: build\cli\Debug\calculator.exe) 

Type an infix expression, e.g. `(3.2+2.2)*(7.5/2.5)`, or `quit` to exit.

## GUI

The graphical calculator uses [wxWidgets](https://www.wxwidgets.org/), which CMake downloads
and builds for you. Nothing needs to be installed by hand. The first build compiles wxWidgets
and takes a few minutes; later builds are fast.

    cmake -S . -B build
    cmake --build build --target calculator_gui

To skip the GUI (and the wxWidgets download) entirely, configure with `-DBUILD_GUI=OFF`:

    cmake -S . -B build -DBUILD_GUI=OFF

Then run it:

    open build/gui/calculator_gui.app            (macOS)
    build\gui\Debug\calculator_gui.exe            (Windows)
    ./build/gui/calculator_gui                   (Linux)

Type an expression in the box and press Enter, or use the on-screen keys. `C` clears,
`<` deletes the last character, and `=` evaluates. Errors appear in red under the box.

## Tests

    ctest --test-dir build --output-on-failure

Tests use [doctest](https://github.com/doctest/doctest) (MIT license), fetched by CMake.

## Project layout

    core/   stacks, infix-to-postfix converter, postfix evaluator (library)
    cli/    command-line program
    gui/    graphical program (wxWidgets)
    tests/  unit tests

## How it works

1. Operators go on a `CharacterStack`; output is a postfix string.
2. The evaluator pushes numbers on a `DoubleStack` and applies each operator to the top two.

## Team

- Gavin wrote the infix to postfix converter as well as the GUI and CLI based interfaces.  
- Liam wrote the stack classes and the postfix evaluator.
