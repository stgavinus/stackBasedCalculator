#pragma once

#include <cstddef>
#include <stdexcept>

class MyStack
{
private:
	int size;
	std::cin >> size;
	
public:

	char* stackArray = new char[size];

	void push(char j)
	{
		bool checkfull = isFull();
		if (checkfull == true)
		{
			std::cout << "Stack is full, cannot push " << j << std::endl;
			return;
		}
		else if (checkfull == false)
		{
			stackArray[top++] = j;
			top++;
			cout << "Pushed " << j << " to stack, at index " << top - 1 << endl;
		}
	}

	double pop()
	{
		bool checkempty = isEmpty();
		if (checkempty == true)
		{
			std::cout << "Stack is empty, cannot pop" << std::endl;
			return -1; // Return -1 to indicate that the stack is empty
		}

		else if (checkempty == false)
		{
			return stackArray[--top];
		}
	}

	double peek()
	{
		if (top <= 0)
		{
			return -1; // Return -1 to indicate that the stack is empty
		}
		return stackArray[top - 1];
	}

	bool isEmpty()
	{
		if (top <= 0)
		{
			return true;
		}
		else 
		{
			return false;
		}
	}

	bool isFull()
	{
		if (top >= size)
		{
			return true;
		}
		else
		{
			return false;
		}
	}

	int size()
	{
		return top;
	}
};