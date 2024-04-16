#include <iostream>
#include <set>
#include <map>
using namespace std;


void test_set1()
{
	// Key模型查找数据在不在
	// set:排序 + 去重
	set<int> s;
	s.insert(5);
	s.insert(1);
	s.insert(4);
	s.insert(6);
	s.insert(2);
	s.insert(1);
	s.insert(6);
	s.insert(5);
	s.insert(2);


	// 中序遍历
	set<int>::iterator it = s.begin();
	while (it != s.end())
	{
		cout << *it << " ";
		++it;
	}
	cout << endl;

	s.erase(5);
	//set<int>::iterator eit = s.find(3);
	auto eit = s.find(3);
	if (eit != s.end())
	{
		s.erase(eit);
	}

	if (s.count(5))
	{
		cout << "5在" << endl;
	}
	else 
	{
		cout << "5不在" << endl;
	}

	for (auto e : s)
	{
		cout << e << " ";
	}
	cout << endl;
}

void test_set2()
{
	set<int> myset;
	set<int>::iterator itlow, itup;

	for (int i = 1; i < 10; i++) myset.insert(i * 10); // 10 20 30 40 50 60 70 80 90

	//itlow = myset.lower_bound(30);
	itlow = myset.lower_bound(25);				  // >= val值位置的iterator
	itup = myset.upper_bound(70);				  // >  val值位置的iterator
	
	// [25, 70]
	myset.erase(itlow, itup);                     // 10 20 80 90

	cout << "myset contains:";
	for (set<int>::iterator it = myset.begin(); it != myset.end(); ++it)
		cout << ' ' << *it;
	cout << '\n';
}

void test_set3()
{
	std::set<int> myset;

	for (int i = 1; i <= 5; i++) myset.insert(i * 10);   // myset: 10 20 30 40 50

	//std::pair<std::set<int>::const_iterator, std::set<int>::const_iterator> ret;
	auto ret = myset.equal_range(25); 
	// 返回pair<iterator,iterator>，第一个iterator返回 >= val值位置，第二个iterator返回 > val值位置

	std::cout << "the lower bound points to: " << *ret.first << endl;
	std::cout << "the upper bound points to: " << *ret.second << endl;
}

void test_set4()
{
	// multiset:排序
	multiset<int> s;
	s.insert(5);
	s.insert(1);
	s.insert(4);
	s.insert(6);
	s.insert(2);
	s.insert(1);
	s.insert(6);
	s.insert(5);
	s.insert(2);

	// 中序遍历
	multiset<int>::iterator it = s.begin();
	while (it != s.end())
	{
		cout << *it << " ";
		++it;
	}
	cout << endl;

	// 有多个重复的值时，fand返回中序第一个val
	it = s.find(2);
	while (it != s.end())
	{
		cout << *it << " ";
		++it;
	}
	cout << endl;

	cout << s.count(5) << endl;

	/*pair<set<int>::iterator, set<int>::iterator> del = s.equal_range(5);
	s.erase(del.first, del.second);*/
	s.erase(5);

	for (auto e : s)
	{
		cout << e << " ";
	}
	cout << endl;
}

void test_map1()
{
	map<string, string> dict;
	dict.insert(pair<string, string>("sort", "排序"));
	dict.insert(pair<const string, string>("insert", "插入"));
	dict.insert(pair<const char*, const char*>("left", "左边"));

	dict["erase"]; // 插入
	cout << dict["erase"] << endl; // 查找
	dict["erase"] = "删除"; // 修改
	cout << dict["erase"] << endl; // 查找
	dict["test"] = "测试"; // 插入+修改
	dict["left"] = "左边、剩余"; // 修改

	dict.insert(make_pair("right", "右边"));
	string s1 = "time", s2 = "时间";
	dict.insert(make_pair(s1, s2));

	map<string, string>::iterator it = dict.begin();
	while (it != dict.end())
	{
		cout << (*it).first << ":" << (*it).second << endl;
		//cout << it.operator->()->first << ":" << it.operator->()->second << endl;
		//cout << it->first << ":" << it->second << endl;
		++it;
	}
	for (auto& kv : dict)
	{
		//kv.first += "1"; // 不可修改
		kv.second += "?";
		cout << kv.first << ":" << kv.second << endl;
	}
}

void test_map2()
{
	string str[] = { "苹果", "西瓜", "苹果", "苹果", "西瓜", "苹果", "西瓜",
		"橘子","苹果", "梨","苹果","橘子" };
	map<string, int> countMap;
	for (auto& i : str)
	{
		/*map<string, int>::iterator ret = countMap.find(i);
		if (ret == countMap.end())
		{
			// 查找不到表示容器中没有数据，插入
			countMap.insert(make_pair(i, 1));
		}
		else
		{
			// 出现次数++
			ret->second++;
		}*/
		// (*( (this->insert(make_pair(k,mapped_type()))) .first)).second
		countMap[i]++;
	}

	for (auto& kv : countMap)
	{
		cout << kv.first << ":" << kv.second << endl;
	}
}

int main()
{
	//test_set4();
	test_map1();

	return 0;
}