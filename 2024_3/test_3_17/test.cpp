//#include <iostream>
//using namespace std;


// 默认生成拷贝构造和赋值重载：
// a、内置类型按照浅拷贝/值拷贝 -- 按byte一个一个拷贝
// b、自定义类型，去调用这个成员拷贝构造/赋值重载
//class Date
//{
//public:
//	Date(int year = 1, int month = 1, int day = 1)
//	{
//		_year = year;
//		_month = month;
//		_day = day;
//	}
//
//	void Print()
//	{
//		cout << _year << "/" << _month << "/" << _day << endl;
//	}
//
//private:
//	int _year;
//	int _month;
//	int _day;
//};
//
//class Stack
//{
//public:
//	Stack(int capacity = 10)
//	{
//		cout << "Stack(int capacity = 10)" << endl;
//
//		_array = (int*)malloc(sizeof(int) * capacity);
//		if (_array == nullptr)
//		{
//			perror("malloc fail");
//			exit(-1);
//		}
//		_size = 0;
//		_capacity = capacity;
//	}
//
//	// 实现拷贝构造的情况
//	// 自己实现了析构函数释放空间，就需要实现拷贝构造
//	Stack(const Stack& st)
//	{
//		_array = (int*)malloc(sizeof(int) * st._capacity);
//		if (_array == nullptr)
//		{
//			perror("malloc fail");
//			exit(-1);
//		}
//
//		memcpy(_array, st._array, sizeof(int) * st._size);
//		_size = st._size;
//		_capacity = st._capacity;
//	}
//
//	void Push(int x)
//	{
//		_array[_size++] = x;
//	}
//
//	~Stack()
//	{
//		cout << "~Stack()" << endl;
//
//		if (_array)
//		{
//			free(_array);
//			_array = nullptr;
//			_size = 0;
//			_capacity = 0;
//		}
//	}
//
//private:
//	int* _array;
//	int _size;
//	int _capacity;
//};
//
//class MyQueue
//{
//private:
//	Stack _pushST;
//	Stack _popST;
//	int _size = 0;
//};
//
//int main()
//{
//	Date d1(2024, 3, 17);
//	d1.Print();
//
//	/*Date d2;
//	d2 = d1;*/
//	Date d2(d1); // 浅拷贝
//	d2.Print();
//
//	// 没有编写拷贝构造函数，此时编译器默认生成的拷贝构造函数是浅拷贝
//	// 这时两个变量指向了同一块空间，会造成以下问题：
//	// 1、插入删除数据会互相影响
//	// 2、析构两次，程序崩溃
//	Stack st1;
//
//	st1.Push(1);
//	st1.Push(2);
//	st1.Push(3);
//
//	Stack st2(st1);
//
//	MyQueue q;
//
//	return 0;
//}

/////////////////////////////////////////////////////////////

// 运算符重载：自定义类型对象可以使用运算符
// 运算符重载是具有特殊函数名的函数，也具有其返回值类型
// 函数名字为：关键字operator后面接需要重载的运算符符号
// 函数原型：返回值类型 operator操作符(参数列表)
// 注意：
// 1、不能通过连接其他符号来创建新的操作符：比如operator@
// 2、重载操作符必须有一个类类型参数
// 3、用于内置类型的运算符，其含义不能改变，例如：内置的整型+，不能改变其含义
// 4、作为类成员函数重载时，其形参看起来比操作数目少1，因为成员函数第一个参数为隐藏的this
// 5、.*  ::  sizeof  ?:  .  以上5个运算符不能重载
//class Date
//{
//public:
//	Date(int year = 1, int month = 1, int day = 1)
//	{
//		_year = year;
//		_month = month;
//		_day = day;
//	}
//
//	void Print()
//	{
//		cout << _year << "/" << _month << "/" << _day << endl;
//	}
//
//	bool operator==(const Date& d)
//	{
//		return _year == d._year
//			&& _month == d._month
//			&& _day == d._day;
//	}
//
//	bool operator<(const Date& d)
//	{
//		if (_year < d._year)
//		{
//			return true;
//		}
//		else if (_year == d._year && _month < d._month)
//		{
//			return true;
//		}
//		else if (_year == d._year && _month == d._month && _day < d._day)
//		{
//			return true;
//		}
//		else
//		{
//			return false;
//		}
//	}
//
//private:
//	int _year;
//	int _month;
//	int _day;
//};
//
////bool operator==(const Date& d1, const Date& d2)
////{
////	return d1._year == d2._year
////		&& d1._month == d2._month
////		&& d1._day == d2._day;
////}
//
//int main()
//{
//	Date d1(2023, 3, 17);
//	Date d2(2024, 3, 17);
//
//	//cout << d1.operator==(d2) << endl;
//	cout << (d1 == d2) << endl; // 转换成d1.operator==(d2)
//	cout << (d1 < d2) << endl;
//
//	Date d3(d1);
//	d3 = d1 = d2;
//	d1.Print();
//	d3.Print();
//
//	return 0;
//}

///////////////////////////////////////////////////

#include "Date.h"

void TestDate1()
{
	Date d1(2024, 3, 17);
	Date d2(2023, 3, 17);
	Date d3(d1);

	d1.Print();
	d2.Print();
	d3.Print();

	cout << (d1 == d2) << endl;
	cout << (d1 != d2) << endl;
	cout << (d1 < d2) << endl;
	cout << (d1 <= d2) << endl;
	cout << (d1 > d2) << endl;
	cout << (d1 >= d2) << endl;
}

void TestDate2()
{
	Date d1(2024, 3, 17);
	Date d2 = d1 + 100;

	d1.Print();
	d2.Print();

	/*++d1;
	d1.Print();
	d1++;
	d1.Print();*/

	/*Date d3(2024, 3, 18);
	d3.Print();
	d3 -= 100;
	d3.Print();
	Date d4 = d3 - (- 100);
	d4.Print();*/

	--d1;
	d1.Print();
	d1--;
	d1.Print();
}

void TestDate3()
{
	Date d1(2024, 3, 18);
	Date d2(638, 5, 10);
	cout << d1 - d2 << endl;
	cout << d2 - d1 << endl;
}

void TestDate4()
{
	Date d1(2024, 3, 18);
	/*d1.operator<<(cout);
	d1 << cout;*/
	cout << d1;
	Date d2;
	cin >> d2;
	cout << d2;
}

int main()
{
	//TestDate1();
	//TestDate2();
	TestDate3();
	//TestDate4();

	return 0;
}