

class DoubleStack
{
private:
    double* data;
    int capacity;
    int top;

    void changeCapacity(int newCapacity);

public:
    explicit DoubleStack(int capacity = 100);
    ~DoubleStack();

    void push(double value);
    double pop();
    double peek() const;
    bool isEmpty() const;
	bool isFull() const;
	int size() const;


    DoubleStack(const DoubleStack&) = delete;
    DoubleStack& operator=(const DoubleStack&) = delete;
};