#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <string>

#include "postfixEvaluator.h"

// Assumes: double postFixEval(const std::string &postfix);
// Invalid postfix should throw a std::exception (main.cpp catches std::exception).

TEST_CASE("evaluator: each operator")
{
    CHECK(postFixEval("3 4 +") == doctest::Approx(7));
    CHECK(postFixEval("9 4 -") == doctest::Approx(5));
    CHECK(postFixEval("6 7 *") == doctest::Approx(42));
    CHECK(postFixEval("8 2 /") == doctest::Approx(4));
    CHECK(postFixEval("7 3 %") == doctest::Approx(1));
    CHECK(postFixEval("2 3 ^") == doctest::Approx(8));
}

TEST_CASE("evaluator: operand order matters for - / % ^")
{
    CHECK(postFixEval("3 9 -") == doctest::Approx(-6));
    CHECK(postFixEval("2 8 /") == doctest::Approx(0.25));
    CHECK(postFixEval("2 3 2 ^ ^") == doctest::Approx(512)); // 2^(3^2)
}

TEST_CASE("evaluator: multi-digit and decimal numbers")
{
    CHECK(postFixEval("300 20 +") == doctest::Approx(320));
    CHECK(postFixEval("3.2 2.2 +") == doctest::Approx(5.4));
}

TEST_CASE("evaluator: results from the assignment sheet")
{
    CHECK(postFixEval("4 8 + 6 5 - * 3 2 - 2 2 + * /") == doctest::Approx(3));
    CHECK(postFixEval("300 20 + 43 23 - * 6 2 + /") == doctest::Approx(800));
    CHECK(postFixEval("8 3 4 * + 2 5 ^ 6 % 9 7 - / -") == doctest::Approx(19));
    CHECK(postFixEval("3.2 2.2 + 7.5 2.5 / *") == doctest::Approx(16.2));
}

TEST_CASE("evaluator: a single number evaluates to itself")
{
    CHECK(postFixEval("42") == doctest::Approx(42));
}

TEST_CASE("evaluator: too few operands is invalid")
{
    CHECK_THROWS(postFixEval("3 +"));
    CHECK_THROWS(postFixEval("+"));
    CHECK_THROWS(postFixEval("12 3 * + "));
}

TEST_CASE("evaluator: leftover operands are invalid")
{
    CHECK_THROWS(postFixEval("1 2"));
    CHECK_THROWS(postFixEval("1 2 3 +"));
}

TEST_CASE("evaluator: empty input is invalid")
{
    CHECK_THROWS(postFixEval(""));
}

TEST_CASE("evaluator: division and modulus by zero are errors")
{
    CHECK_THROWS(postFixEval("5 0 /"));
    CHECK_THROWS(postFixEval("5 0 %"));
}

TEST_CASE("evaluator: unknown tokens are invalid")
{
    CHECK_THROWS(postFixEval("3 4 &"));
    CHECK_THROWS(postFixEval("3 x +"));
}
