#include "Double_Stack.h"

#include <algorithm>
#include <stdexcept>

DoubleStack::DoubleStack(int capacity)
    : data(nullptr), capacity(capacity), top(0)
{
    if (capacity <= 0)
        this->capacity = 10;

    data = new double[this->capacity];
}

DoubleStack::~DoubleStack()
{
    delete[] data;
}

void DoubleStack::changeCapacity(int newCapacity)
{
    if (newCapacity < top)
        throw std::out_of_range("New capacity cannot be smaller than stack size.");

    if (newCapacity <= 0)
        newCapacity = 1;

    double* newArray = new double[newCapacity];

    int valuesToCopy = std::min(newCapacity, top);

    for (int i = 0; i < valuesToCopy; ++i)
        newArray[i] = data[i];

    delete[] data;

    data = newArray;
    capacity = newCapacity;
}

void DoubleStack::push(double value)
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

double DoubleStack::pop()
{
    if (isEmpty())
        throw std::out_of_range("Cannot pop from an empty stack.");

    double value = data[--top];

    if (capacity > 10 && top < capacity / 4)
    {
        int newCapacity = capacity / 2;

        if (newCapacity < 10)
            newCapacity = 10;

        changeCapacity(newCapacity);
    }

    return value;
}

double DoubleStack::peek() const
{
    if (isEmpty())
        throw std::out_of_range("Cannot peek at an empty stack.");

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