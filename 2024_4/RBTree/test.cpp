#include <iostream>
#include <vector>
#include <string>
using namespace std;
//#include "RBTree.h"
#include "MySet.h"
#include "MyMap.h"


//int main()
//{
//	//int a[] = { 16,3,7,11,9,26,18,14,15 };
//	int a[] = { 4,2,6,1,3,5,15,7,16,14 };
//	RBTree<int, int> t;
//	for (auto e : a)
//	{
//		t.Insert(make_pair(e, e));
//	}
//	t.InOrder();
//	cout << t.IsBalance() << endl;
//
//	return 0;
//}

//int main()
//{
//	const int N = 100;
//	vector<int> v;
//	v.reserve(N);
//	srand((unsigned int)time(0));
//
//	for (size_t i = 0; i < N; ++i)
//	{
//		v.push_back(rand());
//	}
//
//	RBTree<int, int> t;
//	for (auto e : v)
//	{
//		t.insert(make_pair(e, e));
//	}
//
//	cout << t.IsBalance() << endl;
//	cout << t.Height() << endl;
//	cout << t.Size() << endl;
//
//	return 0;
//}


void test_set()
{
	ykh::set<int> t;
	t.insert(4);
	t.insert(5);
	t.insert(1);
	t.insert(3);
	t.insert(9);
	t.insert(2);
	t.insert(7);
	t.insert(8);


	ykh::set<int>::iterator it = t.begin();
	while (it != t.end())
	{
		//*it += 1;
		cout << *it << " ";
		++it;
	}
	cout << endl;

	for (auto e : t)
	{
		cout << e << " ";
	}
	cout << endl;
}

void test_map1()
{
	ykh::map<string, string> dict;
	dict.insert(make_pair("left", "左边"));
	dict.insert(make_pair("right", "右边"));
	dict.insert(make_pair("middle", "中间"));

	ykh::map<string, string>::iterator it = dict.begin();
	while (it != dict.end())
	{
		//it->first += "x";
		it->second += "y";
		cout << it->first << ":" << it->second << endl;
		++it;
	}
	cout << endl;
}

void test_map2()
{
	string str[] = { "苹果", "西瓜", "苹果", "苹果", "西瓜", "苹果", "西瓜",
		"橘子","苹果", "梨","苹果","橘子" };
	ykh::map<string, int> countMap;
	for (auto& i : str)
	{
		countMap[i]++;
	}

	for (auto& kv : countMap)
	{
		cout << kv.first << ":" << kv.second << endl;
	}
}

void test()
{
	ykh::set<int> s;
	s.insert(1);
	s.insert(6);
	s.insert(4);
	s.insert(2);

	auto it = s.begin();
	for (size_t i = 0; i < 2; ++i)
	{
		++it;
	}
	cout << *it << endl;

	--it;
	cout << *it << endl;
}

int main()
{
	//test_set();
	test_map1();
	//test();

	return 0;
}


