using namespace std;

#include <iostream>
#include <string>
#include <cmath>
#include "../../Group Project #4/Integer_Stack.h"

double postFixEval(string postfix)
{

    IntStack stack;

    string token;
    size_t length = postfix.size();

    for (size_t i = 0; i <= length; i = i + 1)
    {
        char ch;
        if (i < length)
            ch = postfix[i];
        else
            ch = ' ';

        if (ch != ' ')
        {
            token.push_back(ch);
        }
        else
        {
            //Skip for multiple spaces
            if (token.size() == 0)
            {
                token.clear();
                continue;
            }

            //Check for single-character operator
            bool isOp = false;
            char op = 0;
            if (token.size() == 1)
            {
                op = token[0];
                if (op == '+' || op == '-' || op == '*' || op == '/' || op == '%' || op == '^')
                    isOp = true;
            }

            //Process Operator
            if (isOp)
            {
				//Check for two operands on the stack
                if (stack.size() < 2)
                {
					throw std::invalid_argument("Insufficient operands for operator: ");
                }

                double b = stack.pop();
                double a = stack.pop();
                double res = 0.0;

                if (op == '+')
                {
                    res = a + b;
                }
                if (op == '-')
                {
                    res = a - b;
                }
                if (op == '*')
                {
                    res = a * b;
                }
                if (op == '/')
                {
                    if (b == 0.0)
                    {
                        throw std::domain_error("Division by zero");
                    }
                    res = a / b;
                }
                if (op == '%')
                {
                    if (b == 0.0)
                    {
                        throw std::domain_error("Modulus by zero");
                    }
                    res = std::fmod(a, b);
                }
                if (op == '^')
                {
                    if (a == 0.0 && b < 0.0)
                    {
                        throw std::domain_error("Division by zero");
                    }
                    res = std::pow(a, b);
                }

                stack.push(res);
            }

            else
            {
                //Parse token as decimal
                bool valid = true;
                size_t tlen = token.size();
                size_t idx = 0;
                int sign = 1;

                if (tlen == 0)
                    valid = false;

                //Sign
                if (valid)
                {
                    if (token[0] == '-')
                    {
                        sign = -1;
                        idx = 1;
                    }
                    else if (token[0] == '+')
                    {
                        idx = 1;
                    }
                }

                //Find decimal
                size_t dotPos = string::npos;
                for (size_t j = idx; j < tlen; j = j + 1)
                {
                    char cc = token[j];
                    if (cc == '.')
                    {
                        if (dotPos == string::npos)
                            dotPos = j;
                        else
                        {
                            valid = false; // multiple dots
                            break;
                        }
                    }
                    else
                    {
                        if (cc < '0' || cc > '9')
                        {
                            valid = false;
                            break;
                        }
                    }
                }

                if (!valid)
                {
                    throw std::invalid_argument("Invalid numeric token: " + token);
                }

                //Parse integer part
                long intPart = 0;
                bool hasIntDigits = false;
                size_t intEnd = (dotPos == string::npos) ? tlen : dotPos;
                for (size_t j = idx; j < intEnd; j = j + 1)
                {
                    char cc = token[j];
                    intPart = intPart * 10 + (cc - '0');
                    hasIntDigits = true;
                }

                //Parse decimal part
                double fracPart = 0.0;
                if (dotPos != string::npos)
                {
                    double base = 0.1;
                    bool hasFracDigits = false;
                    for (size_t j = dotPos + 1; j < tlen; j = j + 1)
                    {
                        char cc = token[j];
                        fracPart = fracPart + (double)(cc - '0') * base;
                        base = base * 0.1;
                        hasFracDigits = true;
                    }
                    if (!hasIntDigits && !hasFracDigits)
                    {
                        throw std::invalid_argument("Invalid numeric token: " + token);
                    }
                }
                else
                {
                    if (!hasIntDigits)
                    {
                        throw std::invalid_argument("Invalid numeric token: " + token);
                    }
                }

                double value = (double)intPart + fracPart;
                if (sign < 0)
                    value = -value;

                stack.push(value);
            }

            token.clear();
        }
    }

    //Checks
    if (stack.size() == 0)
    {
        throw std::out_of_range("Stack is empty");
    }
    if (stack.size() > 1)
    {
        throw std::out_of_range("Too many values left on stack after evaluation");
    }

    return stack.pop();
}


