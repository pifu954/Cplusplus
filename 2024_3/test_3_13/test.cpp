#include "test.h"
#include <iostream>
using namespace std;


// 缺省参数不能在函数声明和函数定义中同时出现
// 缺省值必须是常量或全局变量
//void func1(int a = 9)
//{}


// 参数类型不同
//int Add(int a, int b)
//{
//	cout << "int a + int b" << endl;
//	return a + b;
//}
//
//double Add(double a, double b)
//{
//	cout << "double a + double b" << endl;
//	return a + b;
//}


// 参数顺序不同
//void func(int a, char c)
//{
//	cout << "int a, char c" << endl;
//}
//
//void func(char c, int a)
//{
//	cout << "char c, int a" << endl;
//}


// 参数个数不同
//void func()
//{
//	cout << "hello world" << endl;
//}
//
//void func(int a)
//{
//	cout << "hello world" << endl;
//}

// 引用
//void TestRef()
//{
//	int a = 0;
//	cout << "a = " << a << endl;
//	int& i = a;
//	i++;
//	cout << "a = " << a << endl;
//	cout << "&a = " << &a << endl;
//	cout << "&i = " << &i << endl;
//}


//void Swap(int& x, int& y)
//{
//	int tmp = x;
//	x = y;
//	y = tmp;
//}


int main()
{
	//func1();

	/*Add(1, 2);
	Add(1.1, 2.2);*/

	/*func(1, 'c');
	func('c', 1);*/

	//func();
	//func(1);
	// 
	//TestRef();

	/*int a = 0, b = 10;
	Swap(a, b);
	cout << a << endl;
	cout << b << endl;*/

	int i = 10;
	int* p = &i;
	int*& rp = p;
	cout << &p << endl;
	cout << &rp << endl;


	return 0;
}