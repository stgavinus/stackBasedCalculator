#include "Integer_Stack.h"
#include <algorithm>
#include <stdexcept>

IntStack::IntStack(int capacity)
    : data(nullptr), capacity(capacity), top(0)
{
    if (capacity <= 0)
        capacity = 10;
    data = new double[capacity];
}

IntStack::~IntStack()
{
    delete[] data;
}

void IntStack::changeCapacity(int newCapacity)
{
    if (newCapacity < top)
    {
        throw std::out_of_range("stack shrunk when growing");
    }
    if (newCapacity <= 0)
        newCapacity = 1;

    double* newArray = new double[newCapacity];
    int toCopy = std::min(newCapacity, top);
    for (int i = 0; i < toCopy; ++i)
        newArray[i] = data[i];

    delete[] data;
    data = newArray;
    capacity = newCapacity;
}

void IntStack::push(double value)
{
    if (top >= capacity)
    {
        int newCap = capacity * 2;
        if (newCap <= capacity) // overflow guard
            newCap = capacity + 1;
        changeCapacity(newCap);
    }

    data[top++] = value;
}

double IntStack::pop()
{
    if (isEmpty())
    {
        throw std::out_of_range("peek/pop on empty stack");
    }

    --top;
    double val = data[top];

    if (capacity > 10 && top < capacity / 4)
    {
        int newCap = capacity / 2;
        if (newCap < 10) newCap = 10;
        changeCapacity(newCap);
    }

    return val;
}

double IntStack::peek() const
{
    if (isEmpty())
        throw std::out_of_range("peek/pop on empty stack");
    return data[top - 1];
}

bool IntStack::isEmpty() const
{
    return top == 0;
}

bool IntStack::isFull() const
{
    return top >= capacity;
}

int IntStack::size() const
{
    return top;
}