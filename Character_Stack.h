#pragma once
#include <cstddef>
#include <string>

class CharStack
{
private:
    std::string* data;
    int capacity;
    int top;

    void changeCapacity(int newCapacity);

public:
    explicit CharStack(int capacity = 100);
    ~CharStack();

    void push(const std::string& value);
    std::string pop();
    std::string peek() const;
    bool isEmpty() const;
    bool isFull() const;
    int size() const;

    CharStack(const CharStack&) = delete;
    CharStack& operator=(const CharStack&) = delete;
};
