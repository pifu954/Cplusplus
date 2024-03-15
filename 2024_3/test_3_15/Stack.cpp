#include "Stack.h"

void Stack::Init(int n)
{
	a = (int*)malloc(sizeof(int) * n);
	if (a == nullptr)
	{
		perror("malloc fail");
		return;
	}
	size = 0;
	capacity = n;
}

void Stack::Push(int x)
{
	// ...
	a[size++] = x;
}