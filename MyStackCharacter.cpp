#include "MyStackCharacter.h"
#include <iostream>

MyStackCharacter::MyStackCharacter(int capacity)
    : data_(nullptr), capacity_(capacity), top_(0)
{
    if (capacity_ <= 0)
        capacity_ = 1;
    data_ = new char[capacity_];
}

MyStackCharacter::~MyStackCharacter()
{
    delete[] data_;
}

void MyStackCharacter::push(char value)
{
    if (isFull())
    {
        std::cout << "Stack is full, cannot push '" << value << "'" << std::endl;
        return;
    }

    data_[top_] = value;
    std::cout << "Pushed '" << value << "' to stack, at index " << top_ << std::endl;
    ++top_;
}

char MyStackCharacter::pop()
{
    if (isEmpty())
    {
        std::cout << "Stack is empty, cannot pop" << std::endl;
        return '\0'; // sentinel
    }

    --top_;
    return data_[top_];
}

char MyStackCharacter::peek() const
{
    if (isEmpty())
    {
        return '\0';
    }
    return data_[top_ - 1];
}

bool MyStackCharacter::isEmpty() const
{
    return top_ <= 0;
}

bool MyStackCharacter::isFull() const
{
    return top_ >= capacity_;
}

int MyStackCharacter::size() const
{
    return top_;
}