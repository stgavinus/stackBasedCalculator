#include "CharStack.h"
#include <stdexcept>

CharStack::CharStack() : capacity(10), size(0), stackArray(new char[10]) // constructor
{
}

CharStack::~CharStack() // Destructor
{
    delete[] stackArray;
}

void CharStack::changeCapacity(int newCapacity)
{
    if (newCapacity < size)
    {
        throw std::invalid_argument("New capacity cannot be smaller than current size.");
    }
    char *newArray = new char[newCapacity];
    for (int i = 0; i < size; i++)
    {
        newArray[i] = stackArray[i];
    }
    delete[] stackArray;
    stackArray = newArray;
    capacity = newCapacity;
}

void CharStack::push(char c) // put item on top of stack
{
    // Grow when full
    if (size == capacity)
    {
        changeCapacity(capacity * 2);
    }

    stackArray[size++] = c;
}

char CharStack::pop() // take item from top of stack
{
    char topItem = peek(); // throws if empty
    size--;

    // Shrink when mostly empty, but never below the initial capacity
    if (capacity > 10 && size < capacity / 4)
    {
        changeCapacity(capacity / 2);
    }

    return topItem;
}

char CharStack::peek() const // peek at top of stack
{
    if (isEmpty())
        throw std::out_of_range("peek/pop on empty stack");

    return stackArray[size - 1];
}

bool CharStack::isEmpty() const // true if stack is empty
{
    return size == 0;
}