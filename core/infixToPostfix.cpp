#include "infixToPostfix.h"
#include "Character_Stack.h"
#include <cctype>
#include <stdexcept>

static int precedence(char);
static bool isOperator(char);
static bool isDigitChar(char c);

std::string infixToPostfix(const std::string &infix)
{
    bool expectOperand = true;
    std::string postfix;
    CharacterStack stack;

    for (size_t i = 0; i < infix.size(); ++i)
    {
        char c = infix[i];
        // If char is a space, skip it.
        if (std::isspace(static_cast<unsigned char>(c)))
            continue;

        if (expectOperand)
        {
            if (isDigitChar(c) || c == '.') /* read number; expectOperand = false; */
            {
                std::string number;
                bool decimals = false;
                bool hasDigit = false;

                while (i < infix.size() && (isDigitChar(infix[i]) || infix[i] == '.'))
                {
                    if (infix[i] == '.')
                    {
                        if (decimals)
                            throw std::invalid_argument("Too many decimals");
                        decimals = true;
                    }
                    else
                        hasDigit = true;

                    number += infix[i];
                    ++i;
                }
                --i;
                if (!hasDigit)
                    throw std::invalid_argument("Invalid number: '.'");
                postfix += number + ' ';
                expectOperand = false;
            }

            else if (c == '(') // still expecting an operand
            {
                stack.push(c);
            }

            else if (isOperator(c) || c == ')')
                throw std::invalid_argument("Missing operand before '" + std::string(1, c) + "'");
            else
                throw std::invalid_argument(std::string("Invalid character: ") + c);
        }
        else
        {
            if (isOperator(c))
            {
                /* pop higher/equal precedence, push c; expectOperand = true; */
                while (!stack.isEmpty() && (precedence(stack.peek()) > precedence(c) ||
                                            (precedence(stack.peek()) == precedence(c) && c != '^')))
                {
                    postfix += stack.pop();
                    postfix += ' ';
                }
                stack.push(c);
                expectOperand = true;
            }

            else if (c == ')') /* pop until '(' or throw unmatched; stays false */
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

            else if (isDigitChar(c) || c == '.' || c == '(')
                throw std::invalid_argument("Missing operator before '" + std::string(1, c) + "'");
            else
                throw std::invalid_argument(std::string("Invalid character: ") + c);
        }
    }

    if (expectOperand == true)
    {
        throw std::invalid_argument("Expression ends with an operator");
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

static int precedence(char op)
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

static bool isOperator(char c)
{
    return precedence(c) > 0;
}

static bool isDigitChar(char c)
{
    return std::isdigit(static_cast<unsigned char>(c)) != 0;
}