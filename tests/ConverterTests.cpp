#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <stdexcept>
#include <string>
#include <vector>

#include "infixToPostfix.h"

namespace
{
struct Case
{
    std::string infix;
    std::string postfix;
};

// Each row: infix input, expected postfix output.
void checkAll(const std::vector<Case> &cases)
{
    for (const Case &c : cases)
    {
        CAPTURE(c.infix);
        CHECK(infixToPostfix(c.infix) == c.postfix);
    }
}
} // namespace

TEST_CASE("converter: single operators")
{
    checkAll({
        {"1+2", "1 2 +"},
        {"5-3", "5 3 -"},
        {"4*6", "4 6 *"},
        {"8/2", "8 2 /"},
        {"7%3", "7 3 %"},
        {"2^3", "2 3 ^"},
    });
}

TEST_CASE("converter: numbers and whitespace")
{
    checkAll({
        {"42", "42"},
        {"300+20", "300 20 +"},
        {"1.5+2.5", "1.5 2.5 +"},
        {" 1 +  2 ", "1 2 +"},
    });
}

TEST_CASE("converter: operator precedence")
{
    checkAll({
        {"3+4*2", "3 4 2 * +"},
        {"10-2*3", "10 2 3 * -"},
        {"2*3^2", "2 3 2 ^ *"},
        {"2*3%4", "2 3 * 4 %"}, // * / % share a level
    });
}

TEST_CASE("converter: associativity")
{
    checkAll({
        {"8-3-2", "8 3 - 2 -"},       // - is left associative
        {"100/10/5", "100 10 / 5 /"}, // / is left associative
        {"2^3^2", "2 3 2 ^ ^"},       // ^ is right associative
    });
}

TEST_CASE("converter: parentheses")
{
    checkAll({
        {"(1+2)*3", "1 2 + 3 *"},
        {"((1+2)*(3+4))", "1 2 + 3 4 + *"},
        {"((7))", "7"},
        {"2*(3+4)*5", "2 3 4 + * 5 *"},
    });
}

TEST_CASE("converter: examples from the assignment sheet")
{
    checkAll({
        {"(4+8)*(6-5)/((3-2)*(2+2))", "4 8 + 6 5 - * 3 2 - 2 2 + * /"},
        {"(300+20)*(43-23)/(6+2)", "300 20 + 43 23 - * 6 2 + /"},
        {"8+3*4-2^5%6/(9-7)", "8 3 4 * + 2 5 ^ 6 % 9 7 - / -"},
        {"(3.2+2.2)*(7.5/2.5)", "3.2 2.2 + 7.5 2.5 / *"},
    });
}

TEST_CASE("converter: invalid input is rejected with invalid_argument")
{
    const std::vector<std::string> bad = {
        "(1+2",              // unmatched (
        "1+2)",              // unmatched )
        ")",                 // only )
        "a+1",               // letter
        "2&3",               // unknown operator
        "4#5",               // unknown operator
        "1,5+2",             // comma
        "5\xE2\x80\x93" "3", // en dash, as copied from the assignment PDF
        "12*3+",             // sheet example 5: ends with an operator
        "3 +",               // missing operand
        "+3",                // starts with an operator
        "-3+4",              // negative numbers are not supported
        "1 2 +",             // two numbers in a row
        "2(3)",              // missing operator before (
        "(1+)",              // missing operand before )
        "()",                // empty parentheses
        "1.2.3+4",           // two decimal points
        ".+1",               // lone decimal point
        "1+",                // trailing operator
        "",                  // empty
        "   ",               // only spaces
    };

    for (const std::string &infix : bad)
    {
        CAPTURE(infix);
        CHECK_THROWS_AS(infixToPostfix(infix), std::invalid_argument);
    }
}
