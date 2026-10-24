#include "Character_Stack.h"

#include <algorithm>
#include <stdexcept>

CharacterStack::CharacterStack(int capacity)
    : data(nullptr), capacity(capacity), top(0)
{
    if (capacity <= 0)
        this->capacity = 10;

    data = new char[this->capacity];
}

CharacterStack::~CharacterStack()
{
    delete[] data;
}

void CharacterStack::changeCapacity(int newCapacity)
{
    if (newCapacity < top)
        throw std::out_of_range("New capacity cannot be smaller than stack size.");

    if (newCapacity <= 0)
        newCapacity = 1;

    char* newArray = new char[newCapacity];

    int valuesToCopy = std::min(newCapacity, top);

    for (int i = 0; i < valuesToCopy; ++i)
        newArray[i] = data[i];

    delete[] data;

    data = newArray;
    capacity = newCapacity;
}

void CharacterStack::push(char value)
{
    if (top >= capacity)
    {
        int newCapacity = capacity * 2;

        if (newCapacity <= capacity)
            newCapacity = capacity + 1;

        changeCapacity(newCapacity);
    }

    data[top++] = value;
}

char CharacterStack::pop()
{
    if (isEmpty())
        throw std::out_of_range("Cannot pop from an empty stack.");

    char value = data[--top];

    if (capacity > 10 && top < capacity / 4)
    {
        int newCapacity = capacity / 2;

        if (newCapacity < 10)
            newCapacity = 10;

        changeCapacity(newCapacity);
    }

    return value;
}

char CharacterStack::peek() const
{
    if (isEmpty())
        throw std::out_of_range("Cannot peek at an empty stack.");

    return data[top - 1];
}

bool CharacterStack::isEmpty() const
{
    return top == 0;
}

bool CharacterStack::isFull() const
{
    return top >= capacity;
}

int CharacterStack::size() const
{
    return top;
}