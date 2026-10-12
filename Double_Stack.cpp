#include "Integer_Stack.h"
#include <algorithm>
#include <stdexcept>

DoubleStack::DoubleStack(int capacity)
    : data(nullptr), capacity(capacity > 0 ? capacity : 10), top(0)
{
    data = new double[this->capacity];
}

DoubleStack::~DoubleStack()
{
    delete[] data;
}

void DoubleStack::changeCapacity(int newCapacity)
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

void DoubleStack::push(double value)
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

double DoubleStack::pop()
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

double DoubleStack::peek() const
{
    if (isEmpty())
        throw std::out_of_range("peek/pop on empty stack");
    return data[top - 1];
}

bool DoubleStack::isEmpty() const
{
    return top == 0;
}

bool DoubleStack::isFull() const
{
    return top >= capacity;
}

int DoubleStack::size() const
{
    return top;
}