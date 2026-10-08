#pragma once

#include <cstddef>

class MyStackCharacter
{
private:
    char* data_;
    int capacity_;
    int top_;

public:
    explicit MyStackCharacter(int capacity = 100);
    ~MyStackCharacter();

    void push(char value);
    char pop();
    char peek() const;
    bool isEmpty() const;
    bool isFull() const;
    int size() const;

    // disable copy to keep ownership simple
    MyStackCharacter(const MyStackCharacter&) = delete;
    MyStackCharacter& operator=(const MyStackCharacter&) = delete;
};