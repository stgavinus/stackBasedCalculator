#pragma once

#include <cstddef>

class MyStack
{
private:
    double* data_;
    int capacity_;
    int top_;

public:
    explicit MyStack(int capacity = 100);
    ~MyStack();

    void push(double value);
    double pop();
    double peek() const;
    bool isEmpty() const;
    bool isFull() const;
    int size() const;

    // disable copy to keep ownership simple; remove if you want copy semantics
    MyStack(const MyStack&) = delete;
    MyStack& operator=(const MyStack&) = delete;
};