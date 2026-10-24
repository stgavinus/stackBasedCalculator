#pragma once

class CharacterStack
{
private:
    char* data;
    int capacity;
    int top;

    void changeCapacity(int newCapacity);

public:
    explicit CharacterStack(int capacity = 100);
    ~CharacterStack();

    void push(char value);
    char pop();
    char peek() const;
    bool isEmpty() const;
    bool isFull() const;
    int size() const;

    CharacterStack(const CharacterStack&) = delete;
    CharacterStack& operator=(const CharacterStack&) = delete;
};