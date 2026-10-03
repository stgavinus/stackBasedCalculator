#pragma once

class StackX
{
private:
    int maxSize;
    char *stackArray;
    int top;

public:
    StackX();
    ~StackX();
    void push(char j);
    char pop();
    char peek();
    bool isEmpty();
};