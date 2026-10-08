#pragma once

class MyStack
{
private:
    int maxSize;
    char *stackArray;
    int top;

public:
    MyStack();
    ~MyStack();
    void push(char j);
    char pop();
    char peek();
    bool isEmpty();
};