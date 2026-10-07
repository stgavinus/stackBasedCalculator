#include "MyStack.h"
#include <iostream>
using namespace std;

MyStack::MyStack(int capacity)
{
    if (capacity <= 0) capacity = 1;
    capacity_ = capacity;
    top = 0;
    data_.clear();
    data_.reserve(static_cast<size_t>(capacity_));
}

void MyStack::push(char value)
{
    if (isFull())
    {
        std::cout << "Stack is full, cannot push " << static_cast<int>(value) << std::endl;
        return;
    }

    // If a slot already exists at 'top' reuse it, otherwise append
    if (static_cast<int>(data_.size()) > top)
        data_[top] = static_cast<double>(value);
    else
        data_.push_back(static_cast<double>(value));

    std::cout << "Pushed " << static_cast<int>(value) << " to stack, at index " << top << std::endl;
    ++top;
}

char MyStack::pop()
{
    if (isEmpty())
    {
        std::cout << "Stack is empty, cannot pop" << std::endl;
        return static_cast<char>(-1);
    }

    --top;
    double stored = data_[top];
    return static_cast<char>(stored);
}

char MyStack::peek() const
{
    if (top <= 0)
        return static_cast<char>(-1);
    return static_cast<char>(data_[top - 1]);
}

bool MyStack::isEmpty() const
{
    return top <= 0;
}

bool MyStack::isFull() const
{
    return top >= capacity_;
}

int MyStack::size() const
{
    return top;
}
