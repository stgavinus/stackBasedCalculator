#include <cstddef>

class IntStack
{
private:
    double* data;
    int capacity;
    int top;

    void changeCapacity(int newCapacity);

public:
    explicit IntStack(int capacity = 100);
    ~IntStack();

    void push(double value);
    double pop();
    double peek() const;
    bool isEmpty() const;
	bool isFull() const;
	int size() const;


    IntStack(const IntStack&) = delete;
    IntStack& operator=(const IntStack&) = delete;
};