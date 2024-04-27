#include <iostream>
#include <unordered_set>
#include <unordered_map>
#include <set>
#include <vector>
using namespace std;

#include "MyUnorderedSet.h"
#include "MyUnorderedMap.h"
#include "bitset.h"
#include "BloomFilter.h"


void test_unset()
{
	unordered_set<int> s;
	s.insert(5);
	s.insert(8);
	s.insert(2);
	s.insert(3);
	s.insert(4);
	s.insert(2);

	unordered_set<int>::iterator it = s.begin();
	while (it != s.end())
	{
		cout << *it << " ";
		++it;
	}
}

void test_unmap()
{
	unordered_map<string, string> dict;
	dict["left"] = "左边";
	dict["right"] = "右边";
	dict["middle"] = "中间";

	unordered_map<string, string>::iterator it = dict.begin();
	while (it != dict.end())
	{
		cout << it->first << ":" << it->second << endl;
		++it;
	}
}

//int main()
//{
//	//test_unset();
//	test_unmap();
//
//	return 0;
//}

//int main()
//{
//	const size_t N = 1000000;
//
//	unordered_set<int> us;
//	set<int> s;
//
//	vector<int> v;
//	v.reserve(N);
//	srand(unsigned(time(0)));
//	for (size_t i = 0; i < N; ++i)
//	{
//		//v.push_back(rand()); // N比较大时，重复值比较多
//		v.push_back(rand() + i); // 重复值相对较少
//		//v.push_back(i); // 没有重复值，有序
//	}
//
//	size_t begin1 = clock();
//	for (auto e : v)
//	{
//		s.insert(e);
//	}
//	size_t end1 = clock();
//	cout << "set insert:" << end1 - begin1 << endl;
//
//	size_t begin2 = clock();
//	for (auto e : v)
//	{
//		us.insert(e);
//	}
//	size_t end2 = clock();
//	cout << "unordered_set insert:" << end2 - begin2 << endl;
//
//	size_t begin3 = clock();
//	for (auto e : v)
//	{
//		s.find(e);
//	}
//	size_t end3 = clock();
//	cout << "set find:" << end3 - begin3 << endl;
//
//	size_t begin4 = clock();
//	for (auto e : v)
//	{
//		us.find(e);
//	}
//	size_t end4 = clock();
//	cout << "unordered_set find:" << end4 - begin4 << endl;
//
//	cout << "插入数据个数:" << s.size() << endl;
//	cout << "插入数据个数:" << us.size() << endl;
//
//	size_t begin5 = clock();
//	for (auto e : v)
//	{
//		us.erase(e);
//	}
//	size_t end5 = clock();
//	cout << "set erase:" << end5 - begin5 << endl;
//
//	size_t begin6 = clock();
//	for (auto e : v)
//	{
//		us.erase(e);
//	}
//	size_t end6 = clock();
//	cout << "unordered_set erase:" << end6 - begin6 << endl;
//
//	return 0;
//}

void test_ht1()
{
	ykh::unordered_set<int> s;
	int a[] = { 4,14,24,34,5,7,1 };
	for (auto e : a)
	{
		s.insert(e);
	}

	s.insert(3);
}

void test_ht2()
{
	string str[] = { "西瓜", "苹果", "西瓜", "香蕉", "胡桃", "香蕉", "苹果",
		"苹果","胡桃", "西瓜","西瓜","苹果" };
	ykh::unordered_map<string, int> ht;
	for (auto& i : str)
	{
		ht[i]++;
	}
	for (auto i : ht)
	{
		cout << i.first << ":" << i.second << endl;
	}
	cout << endl;
}

//int main()
//{	
//	test_ht2();
//
//	return 0;
//}

//void test_hb()
//{
//	Hash_bucket::HashTable<int, int> ht;
//	int a[] = { 4,2,6,14,25,24,3,9,8,34,7 };
//	for (auto e : a)
//	{
//		ht.Insert(make_pair(e, e));
//	}
//
//	ht.Erase(3);
//}

void Myset1()
{
	ykh::unordered_set<int> s;
	s.insert(1);
	s.insert(2);
	s.insert(6);
	s.insert(5);
	s.insert(3);
	s.insert(13);

	ykh::unordered_set<int>::iterator it = s.begin();
	while (it != s.end())
	{
		//*it += 1;
		cout << *it << " ";
		++it;
	}
	cout << endl;

	for (auto e : s)
	{
		cout << e << " ";
	}
	cout << endl;
}

void MyMap1()
{
	ykh::unordered_map<string, string> dict;
	dict.insert(make_pair("sort", "排序"));
	dict.insert(make_pair("insert", "插入"));
	dict.insert(make_pair("right", "正确"));

	ykh::unordered_map<string, string>::iterator it = dict.begin();
	while (it != dict.end())
	{
		cout << it->first << ":" << it->second << endl;
		++it;
	}
	cout << endl;

	for (auto& kv : dict)
	{
		cout << kv.first << ":" << kv.second <<endl;
	}
	cout << endl;
}

//int main()
//{
//	//test_ht2();
//	Myset1();
//	MyMap1();
//	test_ht2();
//
//	return 0;
//}

//int main()
//{
//	ykh::bitset<100> bs;
//	bs.set(10);
//	bs.set(11);
//
//	cout << bs.test(9) << endl;
//	cout << bs.test(10) << endl;
//	cout << bs.test(11) << endl;
//	cout << bs.test(12) << endl;
//	cout << bs.test(13) << endl;
//	cout << endl;
//
//	bs.reset(11);
//
//	cout << bs.test(9) << endl;
//	cout << bs.test(10) << endl;
//	cout << bs.test(11) << endl;
//	cout << bs.test(12) << endl;
//	cout << bs.test(13) << endl;
//	cout << endl;
//
//	return 0;
//}

//int main()
//{
//	int a[] = { 1,5,6,1,8,9,2,4,6,2,5,7,9 };
//	ykh::twobitset<100> bs;
//	for (auto e : a)
//	{
//		bs.set(e);
//	}
//
//	bs.OncePrint();
//	
//	return 0;
//}

void TestBF()
{
	BloomFilter<100> bf;
	bf.Set("西游记");
	bf.Set("红楼梦");
	bf.Set("水浒传");
	bf.Set("三国演义");

	cout << bf.Test("西游记") << endl;
	cout << bf.Test("红楼梦") << endl;
	cout << bf.Test("水浒传") << endl;
	cout << bf.Test("三国演义") << endl;
	cout << bf.Test("西游记1") << endl;
	cout << bf.Test("三国演义2") << endl;
	cout << bf.Test("史记") << endl;
	cout << bf.Test("资治通鉴") << endl;
}

int main()
{
	TestBF();

	return 0;
}