#include <iostream>
#include <assert.h>
using namespace std;


// C++中一共有6个特殊的成员函数
// 构造函数是特殊的成员函数，构造函数主要任务不是开空间创建对象，而是初始化
// 特征如下：
// 1、函数名与类名相同
// 2、无返回值
// 3、对象实例化时编译器自动调用对应的构造函数
// 4、构造函数可以重载(一个类可以有多个构造函数)

//class Stack
//{
//public:
//	/*Stack()
//	{
//		_a = nullptr;
//		_size = _capacity = 0;
//	}
//
//	Stack(int n)
//	{
//		_a = (int*)malloc(sizeof(int) * n);
//		if (_a == nullptr)
//		{
//			perror("malloc fail");
//			exit(-1);
//		}
//		_capacity = n;
//		_size = 0;
//	}*/

//	Stack(int n = 4)
//	{
//		cout << "Stack()" << endl;
//		_a = (int*)malloc(sizeof(int) * n);
//		if (_a == nullptr)
//		{
//			perror("malloc fail");
//			exit(-1);
//		}
//		_capacity = n;
//		_size = 0;
//	}
//
//	void Push(int x)
//	{
//		//...
//		_a[_size++] = x;
//	}
//
//	//void Destroy()
//	//{
//	//	//...
//	//}
//	~Stack()
//	{
//		cout << "~Stack()" << endl;
//		free(_a);
//		_a = nullptr;
//		_size = _capacity = 0;
//	}
//
//private:
//	int* _a;
//	int _size;
//	int _capacity;
//};
//
//int main()
//{
//	//Stack st; // Stack st()，无参时不带括号;
//	Stack st0;
//	Stack st(4);
//
//	st.Push(1);
//	st.Push(2);
//	st.Push(3);
//	st.Push(4);
//
//	//st.Destroy();
//
//	return 0;
//}


// 析构函数与构造函数功能相反，析构函数不是完成对对象本身的销毁，局部对象销毁工作是由编译器完成的。
// 而对象在销毁时会自动调用析构函数，完成对象中资源的清理工作
// 特征如下：
// 1、析构函数是在类名前加上字符~
// 2、无参数无返回值类型
// 3、一个数只能有一个析构函数，若未显式定义，系统会生成默认的析构函数，析构函数不能重载
// 4、对象生命周期结束时，C++编译系统会自动调用析构函数


//class Date
//{
//public:
//	/*Date()
//	{
//		_year = 1;
//		_month = 1;
//		_day = 1;
//	}
//
//	Date(int year, int month, int day)
//	{
//		_year = year;
//		_month = month;
//		_day = day;
//	}*/
//
//	// 全缺省时不能与无参的初始化同时使用，逻辑上会有歧义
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
//		cout << _year << "年" << _month << "月" << _day << "日" << endl;
//	}
//
//private:
//	int _year;
//	int _month;
//	int _day;
//};
//
//int main()
//{
//	Date d1;
//	Date d2(2024, 3, 16);
//
//	d1.Print();
//	d2.Print();
//
//	return 0;
//}


// 无参的构造函数和全缺省的构造函数都被称为默认构造函数
// 还有没写编译器默认生成的构造函数，都可以认为是默认构造函数
// 不传参就可以调用构造函数，一般建议每个类都提供一个默认构造函数

// 默认生成构造函数/析构函数：
// 1、内置类型成员不做处理
// 2、自定义类型成员，会调用默认构造/析构函数(不用传参数的构造)
//class MyQueue
//{
//public:
//	void Push(int x)
//	{
//
//	}
//
//	Stack _pushST;
//	Stack _popST;
//};
//
//class Date
//{
//public:
//	Date()
//	{
//
//	}
//
//	void Print()
//	{
//		cout << _year << "/" << _month << "/" << _day << endl;
//		cout << _year << "年" << _month << "月" << _day << "日" << endl;
//	}
//
//private:
//	// 基本类型/内置类型
//	
//	// 声明位置给的缺省值
//	int _year = 1;
//	int _month = 1;
//	int _day = 1;
//};
//
//int main()
//{
//	Date d1;
//	d1.Print();
//
//	MyQueue q;
//
//	return 0;
//}


// 拷贝构造函数只有单个形参，该形参是对本类类型对象的引用(一般常用const修饰)
// 在用已存在的类类型对象创建新对象时由编译器自动调用
// 特征如下：
// 1、拷贝构造函数是构造函数的一个重载形式
// 2、拷贝构造函数的参数只有一个且必须是类类型对象的引用
// 使用传值方式编译器直接报错，因为会引发无穷递归调用

// 内置类型，编译器可以直接拷贝
// 自定义类型，需要调用拷贝构造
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
//	// 自定义类型传值传参需要调用拷贝构造函数，调用拷贝构造函数需要传参，会形成无穷递归调用
//	/*Date(Date d)
//	{
//		_year = d._year;
//		_month = d._month;
//		_day = d._day;
//	}*/
//
//	Date(const Date& d)
//	{
//		_year = d._year;
//		_month = d._month;
//		_day = d._day;
//	}
//
//	void Print()
//	{
//		cout << _year << "/" << _month << "/" << _day << endl;
//		cout << _year << "年" << _month << "月" << _day << "日" << endl;
//	}
//
//private:
//	int _year;
//	int _month;
//	int _day;
//};
//
//void func1(Date d)
//{
//
//}
//
//void func2(Date& d)
//{
//
//}
//
//int main()
//{
//	Date d1(2024, 3, 16);
//
//	func1(d1);
//	func2(d1);
//
//	return 0;
//}


class Date
{
public:
	Date(int year = 1, int month = 1, int day = 1)
	{
		_year = year;
		_month = month;
		_day = day;
	}

	Date(const Date& d)
	{
		_year = d._year;
		_month = d._month;
		_day = d._day;
	}

	int GetMonthDay(int year, int month)
	{
		assert(month > 0 && month < 13);

		int monthArray[] = { 0,31,28,31,30,31,30,31,31,30,31,30,31 };
		if (2 == month && ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0))
		{
			return 29;
		}
		return monthArray[month];
	}

	// +=
	Date& AddEqual(int x)
	{
		_day += x;
		while (_day > GetMonthDay(_year, _month))
		{
			_day -= GetMonthDay(_year, _month);
			_month++;
			if (_month == 13)
			{
				_year++;
				_month = 1;
			}
		}
		return *this;
	}

	// +
	Date Add(int x)
	{
		Date tmp(*this);
		tmp._day += x;
		while (tmp._day > GetMonthDay(tmp._year, tmp._month))
		{
			tmp._day -= GetMonthDay(tmp._year, tmp._month);
			tmp._month++;
			if (tmp._month == 13)
			{
				tmp._year++;
				tmp._month = 1;
			}
		}
		return tmp;
	}

	void Print()
	{
		cout << _year << "/" << _month << "/" << _day << endl;
		cout << _year << "年" << _month << "月" << _day << "日" << endl;
	}

private:
	int _year;
	int _month;
	int _day;
};

int main()
{
	Date d1(2024, 3, 16);
	Date d2 = d1.Add(100);
	Date d3 = d1.Add(150);

	d1.Print();
	d2.Print();
	d3.Print();

	return 0;
}