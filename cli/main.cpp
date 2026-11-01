#include "infixToPostfix.h"
#include "postfixEvaluator.h"
#include <print>
#include <iostream>
#include <string>

static void evaluateExpression(const std::string &infix)
{
    try
    {
        std::string postFix = infixToPostfix(infix);
        std::println("Postfix: {}", postFix);
        double result = postFixEval(postFix);

        std::println("Result: {:.15g}", result);
    }
    catch (const std::exception &e)
    {
        std::println(stderr, "Error: {}", e.what());
    }
}

static void runTests()
{
    const std::string tests[] = {
        "(4+8)*(6-5)/((3-2)*(2+2))", // expected 3
        "(300+20)*(43-23)/(6+2)",    // expected 800
        "8+3*4-2^5%6/(9-7)",         // expected 19
        "(3.2+2.2)*(7.5/2.5)",       // expected 16.2
        "12*3+",                     // invalid: ends with an operator
        "5 & 3",                     // invalid: unrecognized operator
        "(3+4",                      // invalid: mismatched parentheses
        "7/0",                       // invalid: division by zero
    };

    std::println("Running built-in tests:");
    for (const std::string &test : tests)
    {
        std::println("\nInfix: {}", test);
        evaluateExpression(test);
    }
    std::println("\nTests complete.\n");
}

int main()
{
    std::string line;

    runTests();

    while (true)
    {
        std::print("Enter an expression (or 'quit'): ");
        if (!std::getline(std::cin, line) || line == "quit")
            break;
        if (line.empty())
            continue;

        evaluateExpression(line);
    }

    return 0;
}