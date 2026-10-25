#include "PostfixEvaluator.h"
#include "Double_Stack.h" 
#include <cmath>
#include <stdexcept>
#include <string>

using namespace std;

double postFixEval(string postfix)
{

    DoubleStack stack;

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
					throw invalid_argument("Insufficient operands for operator: " + token);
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
                        throw domain_error("Division by zero");
                    }
                    res = a / b;
                }
                if (op == '%')
                {
                    if (b == 0.0)
                    {
                        throw domain_error("Modulus by zero");
                    }
                    res = fmod(a, b);
                }
                if (op == '^')
                {
                    if (a == 0.0 && b < 0.0)
                    {
                        throw domain_error("Division by zero");
                    }
                    res = pow(a, b);
                }

                stack.push(res);
                token.clear();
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

                // Find decimal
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
                    throw invalid_argument("Invalid numeric token: " + token);
                }

                // Parse number using stod
                size_t pos = 0;
                double value = stod(token, &pos);

                // Check that the entire token was consumed
                if (pos != token.size())
                {
                    throw invalid_argument("Invalid numeric token: " + token);
                }

                // Check that the token contains at least one digit
                bool hasDigit = false;
                for (size_t j = idx; j < tlen; j = j + 1)
                {
                    if (token[j] >= '0' && token[j] <= '9')
                    {
                        hasDigit = true;
                        break;
                    }
                }

                if (!hasDigit)
                {
                    throw invalid_argument("Invalid numeric token: " + token);
                }

                stack.push(value);

                token.clear();
            }
        }
    }

    //Checks
    if (stack.size() == 0)
    {
        throw out_of_range("Stack is empty");
    }
    if (stack.size() > 1)
    {
        throw out_of_range("Too many values left on stack after evaluation");
    }

    return stack.pop();
}


