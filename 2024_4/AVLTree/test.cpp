#include <iostream>
#include <vector>
using namespace std;
#include "AVLTree.h"


//int main()
//{
//	int a[] = { 16,3,7,11,9,26,18,14,15 };
//	AVLTree<int, int> t;
//	for (auto e : a)
//	{
//		t.insert(make_pair(e, e));
//	}
//	t.InOrder();
//	cout << t.IsBlance() << endl;
//
//	return 0;
//}

int main()
{
	const int N = 100;
	vector<int> v;
	v.reserve(N);
	srand((unsigned int)time(0));

	for (size_t i = 0; i < N; ++i)
	{
		v.push_back(rand());
	}

	AVLTree<int, int> t;
	for (auto e : v)
	{
		t.insert(make_pair(e, e));
		//cout << "Insert: " << e << "->" << t.IsBalance() << endl;
	}

	cout << t.IsBalance() << endl;
	cout << t.Height() << endl;
	cout << t.Size() << endl;

	return 0;
}