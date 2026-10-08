#include "MyStack.h"
#include <iostream>

MyStack::MyStack(int capacity)
    : data_(nullptr), capacity_(capacity), top_(0)
{
    if (capacity_ <= 0)
        capacity_ = 1;
    data_ = new double[capacity_];
}

MyStack::~MyStack()
{
    delete[] data_;
}

void MyStack::push(double value)
{
    if (isFull())
    {
        std::cout << "Stack is full, cannot push " << value << std::endl;
        return;
    }

    data_[top_] = value;
    std::cout << "Pushed " << value << " to stack, at index " << top_ << std::endl;
    ++top_;
}

double MyStack::pop()
{
    if (isEmpty())
    {
        std::cout << "Stack is empty, cannot pop" << std::endl;
        return -1.0; // sentinel; consider throwing in future
    }

    --top_;
    return data_[top_];
}

double MyStack::peek() const
{
    if (isEmpty())
    {
        return -1.0;
    }
    return data_[top_ - 1];
}

bool MyStack::isEmpty() const
{
    return top_ <= 0;
}

bool MyStack::isFull() const
{
    return top_ >= capacity_;
}

int MyStack::size() const
{
    return top_;
}
