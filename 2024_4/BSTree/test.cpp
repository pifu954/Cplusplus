#include <iostream>
using namespace std;
#include "BSTree.h"


void TestBSTree()
{
	BSTree<int> bst;
	int a[] = { 8,3,1,10,6,4,7,14,13 };
	for (auto e : a)
	{
		bst.Insert(e);
	}

	bst.InOrder();
	cout << bst.Find(3) << endl;

	cout << bst.Erase(8) << endl;
}


int main()
{
	TestBSTree();

	return 0;
}