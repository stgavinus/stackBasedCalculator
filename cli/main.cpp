#include "infixToPostfix.h"
#include "postfixEvaluator.h"
#include <print>
#include <iostream>
#include <string>

int main()
{
    std::string line;

    while (true)
    {
        std::print("Enter an expression (or 'quit'): ");
        if (!std::getline(std::cin, line) || line == "quit" || line.empty())
            break;

        try
        {
            std::string postFix = infixToPostfix(line);
            double result = postFixEval(postFix);

            std::println("Result: {}", result);
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
        }
    }

    return 0;
}
