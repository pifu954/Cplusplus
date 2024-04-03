#include <iostream>
#include "priority_queue.h"
using namespace std;


int main()
{
	ykh::priority_queue<int, vector<int>, ykh::greater<int>> q1;

	q1.push(1);
	q1.push(0);
	q1.push(5);
	q1.push(2);
	q1.push(1);
	q1.push(7);

	while (!q1.empty())
	{
		cout << q1.top() << " ";
		q1.pop();
	}
	cout << endl;

	return 0;
}
