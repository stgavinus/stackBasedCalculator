#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <stdexcept>
#include <string>

#include "Character_Stack.h"
#include "Double_Stack.h"

TEST_CASE("CharacterStack: push, peek, pop in LIFO order")
{
    CharacterStack stack;
    CHECK(stack.isEmpty());
    CHECK(stack.size() == 0);

    stack.push('A');
    stack.push('B');
    stack.push('C');

    CHECK_FALSE(stack.isEmpty());
    CHECK(stack.size() == 3);
    CHECK(stack.peek() == 'C');
    CHECK(stack.size() == 3); // peek must not remove anything

    CHECK(stack.pop() == 'C');
    CHECK(stack.pop() == 'B');
    CHECK(stack.pop() == 'A');
    CHECK(stack.isEmpty());
}

TEST_CASE("CharacterStack: empty stack throws on pop and peek")
{
    CharacterStack stack;
    CHECK_THROWS_AS(stack.pop(), std::out_of_range);
    CHECK_THROWS_AS(stack.peek(), std::out_of_range);
}

TEST_CASE("CharacterStack: stores every operator and parenthesis")
{
    const std::string symbols = "+-*/%^()";
    CharacterStack stack;
    for (char c : symbols)
        stack.push(c);

    for (int i = static_cast<int>(symbols.size()) - 1; i >= 0; --i)
        CHECK(stack.pop() == symbols[i]);
}

TEST_CASE("CharacterStack: grows past its starting capacity")
{
    CharacterStack stack(2);
    for (int i = 0; i < 1000; ++i)
        stack.push(static_cast<char>('a' + (i % 26)));

    CHECK(stack.size() == 1000);

    for (int i = 999; i >= 0; --i)
        CHECK(stack.pop() == static_cast<char>('a' + (i % 26)));

    CHECK(stack.isEmpty());
}

TEST_CASE("CharacterStack: shrinking keeps the remaining data")
{
    CharacterStack stack;
    for (int i = 0; i < 500; ++i)
        stack.push(static_cast<char>('a' + (i % 26)));

    for (int i = 499; i >= 20; --i)
        stack.pop();

    CHECK(stack.size() == 20);
    for (int i = 19; i >= 0; --i)
        CHECK(stack.pop() == static_cast<char>('a' + (i % 26)));

    stack.push('Z'); // still usable after shrinking
    CHECK(stack.peek() == 'Z');
}

TEST_CASE("CharacterStack: zero or negative capacity still works")
{
    CharacterStack zero(0);
    CharacterStack negative(-5);
    zero.push('x');
    negative.push('y');
    CHECK(zero.peek() == 'x');
    CHECK(negative.peek() == 'y');
}

TEST_CASE("CharacterStack: isFull and automatic growth")
{
    CharacterStack stack(2);
    CHECK_FALSE(stack.isFull());
    stack.push('a');
    stack.push('b');
    CHECK(stack.isFull());
    stack.push('c'); // grows instead of failing
    CHECK(stack.size() == 3);
}

TEST_CASE("DoubleStack: push, peek, pop in LIFO order")
{
    DoubleStack stack;
    CHECK(stack.isEmpty());

    stack.push(1.25);
    stack.push(2.50);
    stack.push(3.75);

    CHECK(stack.size() == 3);
    CHECK(stack.peek() == 3.75);
    CHECK(stack.size() == 3);

    CHECK(stack.pop() == 3.75);
    CHECK(stack.pop() == 2.50);
    CHECK(stack.pop() == 1.25);
    CHECK(stack.isEmpty());
}

TEST_CASE("DoubleStack: empty stack throws on pop and peek")
{
    DoubleStack stack;
    CHECK_THROWS_AS(stack.pop(), std::out_of_range);
    CHECK_THROWS_AS(stack.peek(), std::out_of_range);
}

TEST_CASE("DoubleStack: zero, negative and fractional values")
{
    DoubleStack stack;
    stack.push(0.0);
    stack.push(-4.5);
    stack.push(300.0);
    stack.push(0.1);

    CHECK(stack.pop() == 0.1);
    CHECK(stack.pop() == 300.0);
    CHECK(stack.pop() == -4.5);
    CHECK(stack.pop() == 0.0);
}

TEST_CASE("DoubleStack: growth and shrinking keep the data")
{
    DoubleStack stack(2);
    for (int i = 0; i < 1000; ++i)
        stack.push(i * 0.5);

    CHECK(stack.size() == 1000);

    for (int i = 999; i >= 0; --i)
        CHECK(stack.pop() == i * 0.5);

    CHECK(stack.isEmpty());
}

TEST_CASE("DoubleStack: zero capacity works and isFull reports correctly")
{
    DoubleStack zero(0);
    zero.push(1.5);
    CHECK(zero.peek() == 1.5);

    DoubleStack stack(2);
    CHECK_FALSE(stack.isFull());
    stack.push(1);
    stack.push(2);
    CHECK(stack.isFull());
}

TEST_CASE("DoubleStack: push, push, pop, pop, push like the evaluator")
{
    DoubleStack stack;
    stack.push(3);
    stack.push(4);
    double b = stack.pop();
    double a = stack.pop();
    stack.push(a + b);

    CHECK(stack.size() == 1);
    CHECK(stack.peek() == 7);
}
