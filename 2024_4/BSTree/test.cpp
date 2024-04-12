#include <iostream>
#include <string>
using namespace std;
#include "BSTree.h"


void TestBSTree1()
{
	Key::BSTree<int> bst;
	int a[] = { 8,3,1,10,6,4,7,14,13 };
	for (auto e : a)
	{
		bst.Insert(e);
	}

	for (auto e : a)
	{
		bst.Erase(e);
		bst.InOrder();
	}
}

void TestBSTree2()
{
	Key::BSTree<int> bst;
	int a[] = { 8,3,1,10,6,4,7,14,13 };
	for (auto e : a)
	{
		bst.Insert(e);
	}

	cout << "查找结果：" << bst.FindR(0) << endl;
	cout << "查找结果：" << bst.FindR(8) << endl;
	cout << "查找结果：" << bst.FindR(3) << endl;
	cout << "查找结果：" << bst.FindR(12) << endl;

	bst.InsertR(0);
	bst.InOrder();

	for (auto e : a)
	{
		bst.EraseR(e);
		bst.InOrder();
	}
	cout << bst.Find(0) << endl;
}

void TestBSTree3()
{
	Key::BSTree<int> t1;
	int a[] = { 8,3,1,10,6,4,7,14,13 };
	for (auto e : a)
	{
		t1.Insert(e);
	}
	t1.InOrder();

	Key::BSTree<int> t2(t1);
	t2.InOrder();

	Key::BSTree<int> t3;

	t3 = t1;
	t3.InOrder();
}

void TestBSTree4()
{
	Key_Value::BSTree<string, string> game;
	game.Insert("荒野大镖客：救赎2", "Red Dead Redemption2");
	game.Insert("群星", "Stellaris");
	game.Insert("博德之门3", "Baldur's Gate 3");
	game.Insert("Apex英雄", "Apex legends");
	game.Insert("艾尔登法环", "Elden Ring");

	string str;
	while (cin >> str)
	{
		Key_Value::BSTreeNode<string, string>* ret = game.Find(str);
		if (ret)
		{
			cout << ": " << ret->_value << endl;
		}
		else
		{
			cout << "未找到对应英文名" << endl;
		}
	}
}

void TestBSTree5()
{
	string str[] = { "苹果", "西瓜", "苹果", "苹果", "西瓜", "苹果", "西瓜",
		"橘子","苹果", "梨","苹果","橘子" };

	Key_Value::BSTree<string, int> countTree;
	for (auto e : str)
	{
		auto res = countTree.Find(e);
		if (res == nullptr)
		{
			countTree.Insert(e, 1);
		}
		else
		{
			res->_value++;
		}
	}

	countTree.InOrder();
}

int main()
{
	TestBSTree5();

	return 0;
}