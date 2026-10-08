#pragma once

class CharStack
{
private:
    int capacity;
    int size;
    char *stackArray;

    void changeCapacity(int);

public:
    CharStack();
    ~CharStack();

    // We don't need copy constructors so these are in place to make a compile error if we try and copy.
    CharStack(const CharStack &) = delete;
    CharStack &operator=(const CharStack &) = delete;

    void push(char);
    char pop();
    char peek() const;
    bool isEmpty() const;
};