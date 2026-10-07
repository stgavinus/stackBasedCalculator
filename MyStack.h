#pragma once

#include <vector>
#include <stdexcept>

class MyStack
{
private:
    std::vector<double> data_;
    int capacity_;
    int top = 0;

public:
    explicit MyStack(int capacity = 100);

    void push(char value);
    char pop();
    char peek() const;
    bool isEmpty() const;
    bool isFull() const;
    int size() const;
};