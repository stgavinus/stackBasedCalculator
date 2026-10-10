#include "Character_Stack.h"
#include <algorithm>
#include <stdexcept>

CharStack::CharStack(int capacity)
    : data(nullptr), capacity(capacity), top(0)
{
    if (capacity <= 0)
        capacity = 10;
    data = new std::string[capacity];
}

CharStack::~CharStack()
{
    delete[] data;
}

void CharStack::changeCapacity(int newCapacity)
{
    if (newCapacity < top)
    {
        throw std::out_of_range("stack shrunk when growing");
    }
    if (newCapacity <= 0)
        newCapacity = 1;

    std::string* newArray = new std::string[newCapacity];
    int toCopy = std::min(newCapacity, top);
    for (int i = 0; i < toCopy; ++i)
        newArray[i] = data[i];

    delete[] data;
    data = newArray;
    capacity = newCapacity;
}

void CharStack::push(const std::string& value)
{
    if (top >= capacity)
    {
        int newCap = capacity * 2;
        if (newCap <= capacity)
            newCap = capacity + 1;
        changeCapacity(newCap);
    }

    data[top++] = value;
}

std::string CharStack::pop()
{
    if (isEmpty())
    {
        throw std::out_of_range("peek/pop on empty stack");
    }

    --top;
    std::string val = data[top];

    if (capacity > 10 && top < capacity / 4)
    {
        int newCap = capacity / 2;
        if (newCap < 10) newCap = 10;
        changeCapacity(newCap);
    }

    return val;
}

std::string CharStack::peek() const
{
    if (isEmpty())
        throw std::out_of_range("peek/pop on empty stack");
    return data[top - 1];
}

bool CharStack::isEmpty() const
{
    return top == 0;
}

bool CharStack::isFull() const
{
    return top >= capacity;
}

int CharStack::size() const
{
    return top;
}
