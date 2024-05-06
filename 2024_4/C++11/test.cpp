#define _CRT_SECURE_NO_WARNINGS 1

#include <iostream>
#include <vector>
#include <list>
#include <map>
#include <algorithm>
#include <functional>
#include <assert.h>
using namespace std;

#include "list.h"


struct Point
{
	int _a = 0;
	int _b = 0;
};

// 列表初始化
//int main()
//{
//	int arr1[] = { 1,2,3,4,5 };
//	int arr2[3] = { 7,8,9 };
//	Point p = { 1,2 };
//	cout << p._a << " ";
//	cout << p._b << endl;
//
//	return 0;
//}

struct Date
{
	Date(int year, int month, int day)
		:_year(year)
		, _month(month)
		, _day(day)

	{
		cout << "Date(int year, int month, int day)" << endl;
	}

	int _year;
	int _month;
	int _day;
};

// 一切都可以使用列表初始化
// 可以省略掉=
//int main()
//{
//	int i = 0;
//	int j = { 0 };
//	int k{ 0 };
//	int arr1[]{ 1,2,3,4,5 };
//	int arr2[3]{ 7,8,9 };
//	Point p{ 1,2 };
//
//	cout << i << " " << j << " " << k << " " << endl;
//	cout << p._a << " ";
//	cout << p._b << endl;
//
//	Date d1(2024, 4, 28);
//
//	// 类型转换    构造+拷贝构造 -->  优化为直接构造
//	Date d2 = { 2024,4,28 };
//	Date d3{ 2024,4,28 };
//
//	const Date& d4 = { 2024,4,28 };
//
//	return 0;
//}


//int main()
//{
//	vector<int> v = { 1,2,3,4,5 };
//	list<int> lt = { 10,20,30,40,50 };
//
//	// 多参数构造类型转换  构造+拷贝构造 -->  优化为直接构造
//	// 跟对应构造函数参数个数匹配
//	// Date d1 = { 2024,4,28,10 };
//	Date d1 = { 2024,4,28 };
//
//	auto il1 = { 1,2,3,4,5 };
//	cout << typeid(il1).name() << endl;
//
//	initializer_list<int> il2{ 10,20,30,40,50 };
//	initializer_list<int>::iterator it = il2.begin();
//	while (it != il2.end())
//	{
//		cout << *it << " ";
//		++it;
//	}
//	cout << endl;
//
//	for (auto e : il2)
//	{
//		cout << e << " ";
//	}
//	cout << endl;
//
//	pair<string, string> kv = { "insert", "插入" };
//	map<string, string> dict = { kv, {"find", "查找"}, {"erase", "删除"} };
//	for (auto& e : dict)
//	{
//		cout << e.first << "：" << e.second << endl;
//	}
//
//	return 0;
//}


//int main()
//{
//	int i = 0;
//	double d = 1.1;
//
//	// 类型以字符串形式获取
//	cout << typeid(i).name() << endl;
//	cout << typeid(d).name() << endl;
//
//	// typeid(i).name() j;
//	auto ret = i * d;
//
//	// 当需要使用ret类型实例化vector时
//	// 可以使用decltype推导对象类型，decltype推导出的类型是可以使用的
//	// 可以用来作为模板实参，或者定义对象
//	decltype(ret) a = 10;
//	cout << a << " " << typeid(a).name() << endl;
//
//	vector<decltype(ret)> v;
//	v.push_back(i);
//	v.push_back(d);
//
//	for (auto e : v)
//	{
//		cout << e << " " << typeid(e).name() << endl;
//	}
//
//	return 0;
//}


// 什么是左值？什么是左值引用
// 左值就是一个表示数据的表达式(如变量名或解引用的指针)，我们可以获取它的地址
// 一般可以对它赋值，左值可以出现在赋值符号的左边，右值不能出现在赋值符号左边
// 定义是const修饰符后的左值，不能给他赋值，但是可以取地址
// 左值引用就是给左值的引用，给左值取别名
//int main()
//{
//	// i,p,x 都是左值
//	int i = 10;
//	int* p = new int(0);
//	const int x = 2;
//
//	// 以下是对i,p,x的左值引用
//	int& ri = i;
//	int*& rp = p;
//	const int& rx = x;
//
//	cout << ri << endl;
//	cout << *rp << endl;
//	cout << rx << endl;
//
//	return 0;
//}


// 什么是右值？什么是右值引用
// 右值也是一个表示数据的表达式，如：字面常量、表达式返回值、函数返回值(不能是左值引用返回)等
// 右值可以出现在赋值符号的右边，但是不能出现在赋值符号左边，右值不能取地址
// 右值引用就是给右值的引用，给右值取别名
//int add(int a, int b)
//{
//	return a + b;
//}
//
//int main()
//{
//	int x = 10, y = 20;
//
//	//	以下都是右值
//	// 10
//	// x - y
//	// add(x, y)
//
//	// 以下是对右值的右值引用
//	int&& rri = 10;
//	int&& rrj = x - y;
//	int&& rrk = add(x, y);
//
//	cout << rri << endl;
//	cout << rrj << endl;
//	cout << rrk << endl;
//
//	return 0;
//}


//int main()
//{
//	int i = 10;
//	int& j = i;
//	// 左值引用不能给右值取别名，但是const左值引用可以
//	const int& r1 = 30;
//	const int& r2 = i + j;
//
//	cout << r1 << endl;
//	cout << r2 << endl;
//
//	// 右值引用不能给左值取别名，但是右值引用可以给move(左值)取别名
//	int&& rr1 = move(i);
//
//	return 0;
//}


namespace ykh
{
	class string
	{
	public:
		typedef char* iterator;
		iterator begin()
		{
			return _str;
		}

		iterator end()
		{
			return _str + _size;
		}

		string(const char* str = "")
			:_size(strlen(str))
			, _capacity(_size)
		{
			cout << "string(char* str) -- 构造" << endl;

			_str = new char[_capacity + 1];
			strcpy(_str, str);
		}

		// s1.swap(s2)
		void swap(string& s)
		{
			::swap(_str, s._str);
			::swap(_size, s._size);
			::swap(_capacity, s._capacity);
		}

		// 拷贝构造
		string(const string& s)
		{
			cout << "string(const string& s) -- 深拷贝" << endl;

			/*string tmp(s._str);
			swap(tmp);*/
			_str = new char[s._capacity + 1];
			strcpy(_str, s._str);
			_size = s._size;
			_capacity = s._capacity;
		}

		// 移动构造
		string(string&& s)
		{
			cout << "string(string&& s) -- 移动拷贝" << endl;

			swap(s);
		}

		// 赋值重载
		string& operator=(const string& s)
		{
			cout << "string& operator=(const string& s) -- 深拷贝" << endl;
			/*string tmp(s);
			swap(tmp);*/
			if (this != &s)
			{
				char* tmp = new char[s._capacity + 1];
				strcpy(tmp, s._str);

				delete[] _str;
				_str = tmp;
				_size = s._size;
				_capacity = s._capacity;
			}

			return *this;
		}

		// 移动赋值
		string& operator=(string&& s)
		{
			cout << "string operator=(string&& s) -- 移动赋值" << endl;

			swap(s);
			return *this;
		}

		~string()
		{
			delete[] _str;
			_str = nullptr;
		}

		char& operator[](size_t pos)
		{
			assert(pos < _size);
			return _str[pos];
		}

		void reserve(size_t n)
		{
			if (n > _capacity)
			{
				char* tmp = new char[n + 1];
				strcpy(tmp, _str);
				delete[] _str;
				_str = tmp;

				_capacity = n;
			}
		}

		void push_back(char ch)
		{
			if (_size >= _capacity)
			{
				size_t newcapacity = _capacity == 0 ? 4 : _capacity * 2;
				reserve(newcapacity);
			}

			_str[_size] = ch;
			++_size;
			_str[_size] = '\0';
		}

		//string operator+=(char ch)
		string& operator+=(char ch)
		{
			push_back(ch);
			return *this;
		}

		const char* c_str() const
		{
			return _str;
		}
	private:
		char* _str = nullptr;
		size_t _size = 0;
		size_t _capacity = 0; // 不包含最后做标识的\0
	};

	ykh::string to_string(int x)
	{
		ykh::string ret;
		while (x)
		{
			int val = x % 10;
			x /= 10;
			ret += ('0' + val);
		}

		reverse(ret.begin(), ret.end());

		return ret;
	}
}

//int main()
//{
//	//ykh::string s = ykh::to_string(12345);
//
//	//s = ykh::to_string(12345);
//
//	ykh::list<ykh::string> lt;
//	ykh::string s1("hello world");
//	lt.push_back(s1);
//
//	lt.push_back("11111");
//
//	lt.push_back(ykh::to_string(12345));
//
//	return 0;
//}

//void fun(int& x) { cout << "左值引用" << endl; }
//void fun(const int& x) { cout << "const 左值引用" << endl; }
//
//void fun(int&& x) { cout << "右值引用" << endl; }
//void fun(const int&& x) { cout << "const 右值引用" << endl; }
//
//// 模板函数：万能引用
//template<class T>
//void PerfectForward(T&& t)
//{
//	// 右值不能被修改，但是右值引用后右值需要被修改
//	// 所以右值属性被修改为左值，否则无法实现移动构造和移动赋值
//	// 期望保持实参属性，可以使用完美转发
//	fun(forward<T>(t));
//}
//
//int main()
//{
//	PerfectForward(10);		// 右值
//
//	int a = 20;
//	PerfectForward(a);		// 左值
//	PerfectForward(move(a));// 右值
//
//	const int b = 5;
//	PerfectForward(b);		// 左值
//	PerfectForward(move(b));// 右值
//
//	return 0;
//}


// 6个默认成员函数，C++11新增两个：移动构造函数和移动赋值运算符重载
// 针对移动构造函数和移动赋值运算符重载于以下注意点：
// 
// 1)如果自己没有实现移动构造函数，且没有实现析构函数、拷贝构造、拷贝赋值重载中任意一个
// 那么编译器会自动生成一个默认移动构造。默认生成的移动构造函数，对于内置类型成员会执行逐成员按字节拷贝
// 自定义类型成员，则需要看这个成员是否实现移动构造
// 如果实现了就调用移动构造，没有实现就调用拷贝构造
// 
// 2)如果自己没有实现移动赋值重载函数，且没有实现析构函数、拷贝构造、拷贝赋值重载中任意一个
// 那么编译器会自动生成一个默认移动赋值。默认生成的移动赋值函数，对于内置类型成员会执行逐成员按字节拷贝
// 自定义类型成员，则需要看这个成员是否实现移动赋值
// 如果实现了就调用移动赋值，没有实现就调用拷贝赋值
// 
// 3)如果提供了移动构造或移动赋值，那么编译器不会自动拷贝构造和拷贝赋值

//class Person
//{
//public:
//	Person(const char* name = "", int age = 0)
//		:_name(name)
//		, _age(age)
//	{}
//
//	/*Person(const Person& s)
//		:_name(s._name)
//		, _age(s._age)
//	{}*/
//
//	/*Person& operator=(const Person& s)
//	{
//		if (this != &s)
//		{
//			_name = s._name;
//			_age = s._age;
//		}
//
//		return *this;
//	}*/
//
//	// delete：禁止编译器生成默认函数
//	//Person(Person&& p) = delete;
//
//	// default：强制编译器生成默认函数
//	Person(const Person& p) = default;
//	//Person(Person&& p) = default;
//
//	/*~Person()
//	{}*/
//
//private:
//	ykh::string _name;
//	int _age;
//};
//
//int main()
//{
//	Person p1;
//	Person p2(p1);			// 默认的拷贝构造
//	Person p3 = move(p1);	// 默认的移动构造
//
//	return 0;
//}

// Args是一个模板参数包，args是一个函数形参参数包
// 声明一个参数包Args... args，这个参数包可以包含0到任意个模板参数
//template<class ...Args>
//void ShowList(Args... args)
//{
//	cout << sizeof...(args) << endl;
//	
//	// 不支持这么使用
//	for (size_t i = 0; i < sizeof...(args); ++i)
//	{
//		cout << args[i] << " ";
//	}
//	cout << endl;
//}

//void _ShowList()
//{
//	cout << endl;
//}
//
//// 编译时递归推演
//// 第一个模板参数依次解析获取参数值
//template <class T, class ...Args>
//void _ShowList(const T& val, Args... args)
//{
//	cout << val << " ";
//	_ShowList(args...);
//}
//
//template<class ...Args>
//void ShowList(Args... args)
//{
//	_ShowList(args...);
//}

// 展开函数
//template<class T>
//int PrintArgs(T&& t)
//{
//	cout << t << " ";
//	return 0;
//}
//
//template <class ...Args>
//void ShowList(Args... args)
//{
//	// 初始化arr，强行让编译器解析参数包，参数包有几个参数，PrintArgs就依次推演生成几个
//	int arr[] = { PrintArgs(args)... };
//	cout << endl;
//}
//
//int main()
//{
//	ShowList(1);
//	ShowList(1, 'x');
//	ShowList(1, 2.2, 'y');
//	ShowList(1, 2, 3, 4.4);
//
//	return 0;
//}

//int main()
//{
//	ykh::list<pair<ykh::string, int>> lt;
//	cout << endl;
//
//	lt.push_back(make_pair("11111", 1));
//	lt.emplace("22222", 2);
//
//	return 0;
//}

struct Goods
{
	string _name;
	double _price;
	int _evaluate;

	Goods(const char* name, double price, int evaluate)
		:_name(name)
		,_price(price)
		,_evaluate(evaluate)
	{}
};

//int main()
//{
//	vector<Goods> v = { {"苹果",2.1,4},{"香蕉", 3, 5},{"西瓜",2.5,5},{"桃子",3.2,3} };
//	sort(v.begin(), v.end(), [](const Goods& g1, const Goods& g2) {return g1._evaluate > g2._evaluate; });
//
//	return 0;
//}

//int main()
//{
//	// 匿名函数对象
//	auto f1 = [](int x) {cout << x << endl; return 0; };
//	f1(1);
//
//	return 0;
//}

// 包装器
void y_swap(int& x, int& y)
{
	int tmp = x;
	x = y;
	y = tmp;
}

struct Swap
{
	void operator()(int& x, int& y)
	{
		int tmp = x;
		x = y;
		y = tmp;
	}
};

//int main()
//{
//	int x = 10, y = 20;
//	cout << x << " " << y << endl;
//	auto swaplambda = [](int& x, int& y)
//		{
//			int tmp = x;
//			x = y;
//			y = tmp;
//		};
//	function<void(int&, int&)> f1(y_swap);
//	f1(x, y);
//	cout << x << " " << y << endl;
//
//	function<void(int&, int&)> f2 = Swap();
//	f2(x, y);
//	cout << x << " " << y << endl;
//
//	function<void(int&, int&)> f3 = swaplambda;
//	f3(x, y);
//	cout << x << " " << y << endl;
//
//	map<string, function<void(int&, int&)>> cmdOP = {
//		{"函数指针", y_swap},
//		{"仿函数", Swap()},
//		{"lambda", swaplambda} };
//
//	cmdOP["函数指针"](x, y);
//	cout << x << " " << y << endl;
//
//	return 0;
//}

class Plus
{
public:
	static int plusi(int a, int b)
	{
		return a + b;
	}
	double plusd(double a, double b)
	{
		return a + b;
	}
};

int main()
{
	// 成员函数取地址比较特殊，要加类域和&
	function<int(int, int)> f1 = &Plus::plusi;
	cout << f1(10, 20) << endl;

	function<double(Plus*, double, double)> f2 = &Plus::plusd;
	Plus ps;
	cout << f2(&ps, 10.1, 20.2) << endl;

	function<double(Plus, double, double)> f3 = &Plus::plusd;
	cout << f3(Plus(), 11.1, 22.2) << endl;

	function<double(double, double)> f4 = bind(&Plus::plusd, Plus(), placeholders::_1, placeholders::_2);
	cout << f4(22.2, 33.3) << endl;

	return 0;
}

int Sub(int a, int b)
{
	return a - b;
}

//int main()
//{
//	function<int(int, int)> f1 = Sub;
//	cout << f1(10, 5) << endl;
//
//	// 调整参数顺序
//	function<int(int, int)> f2 = bind(Sub, placeholders::_2, placeholders::_1);
//	cout << f2(10, 5) << endl;
//
//	// 调整参数个数，可以通过bind时写死固定
//	function<int(int)> f3 = bind(Sub, 15, placeholders::_1);
//	cout << f3(10) << endl;
//
//	return 0;
//}