#include "infixToPostfix.h"
#include "Stack.h"
#include <cctype>
#include <stdexcept>

int precedence(char);
bool isOperator(char);

std::string infixToPostfix(const std::string &infix)
{
    std::string postfix;
    MyStack stack;

    for (size_t i = 0; i < infix.size(); ++i)
    {
        char c = infix[i];
        // If char is a space, skip it.
        if (std::isspace(static_cast<unsigned char>(c)))
            continue;
        // If char is an operand, add it to the postfix string.
        if (std::isdigit(static_cast<unsigned char>(c)) || c == '.')
        {
            std::string number;
            while (i < infix.size() && (std::isdigit(static_cast<unsigned char>(infix[i])) || infix[i] == '.'))
            {
                number += infix[i];
                ++i;
            }
            --i;
            postfix += number + ' ';
        }
        // If char is an operator:
        else if (isOperator(c))
        {
            while (!stack.isEmpty() && (precedence(stack.peek()) > precedence(c) ||
                                        (precedence(stack.peek()) == precedence(c) && c != '^')))
            {
                postfix += stack.pop();
                postfix += ' ';
            }
            stack.push(c);
        }
        // If char is '('
        else if (c == '(')
        {
            stack.push(c);
        }
        // If char is ')'
        else if (c == ')')
        {
            while (!stack.isEmpty() && stack.peek() != '(')
            {
                postfix += stack.pop();
                postfix += ' ';
            }
            if (!stack.isEmpty())
                stack.pop();
            else
                throw std::invalid_argument("Mismatched parentheses: unmatched ')'");
        }
        else
        {
            throw std::invalid_argument(std::string("Invalid character: ") + c);
        }
    }

    while (!stack.isEmpty())
    {
        if (stack.peek() == '(')
            throw std::invalid_argument("Mismatched parentheses: unmatched '('");
        postfix += stack.pop();
        postfix += ' ';
    }

    if (!postfix.empty())
        postfix.pop_back();

    return postfix;
}

int precedence(char op)
{
    switch (op)
    {
    case '^':
        return 3;
    case '*':
    case '/':
    case '%':
        return 2;
    case '+':
    case '-':
        return 1;
    default:
        return 0; // not an operator
    }
}

bool isOperator(char c)
{
    return precedence(c) > 0;
}