#include <iostream>
#include <assert.h>
#include <time.h>
using namespace std;


typedef struct Node
{
	struct Node* next;
	int val;
}Node, *Pnode;

typedef struct Node* Pnode;


// 1、做参数
// 输出型参数
// 形参的改变，影响实参
//void Swap(int* p1, int* p2)
//{
//
//}
//
//void Swap(int& p1, int& p2)
//{
//
//}


// 2、做返回值
// 引用返回
// (1)减少拷贝
// (2)调用者可以修改返回对象
// 
// 函数返回时不是直接拷贝给接收的变量
// 返回数据较小时直接存放到寄存器，再由寄存器拷贝至接收变量
// 返回数据较大时可能会在上一层栈帧开辟一片空间，返回先存放到空间中在拷贝
//#define N 10
//typedef struct Array
//{
//	int a[N];
//	int size;
//}AY;

//int& Count()
//{
//	static int n = 0;
//	n++;
//
//	return n;
//}

//int Count()
//{
//	int n = 0;
//	n++;
//
//	return n;
//}

//int& PosAy(AY& ay, int i)
//{
//	assert(i < N);
//
//	return ay.a[i];
//}
//
//int main()
//{
//	/*int ret = Count();*/
//	/*cout << ret << endl;
//	cout << ret << endl;*/
//
//	AY ay;
//	for (int i = 0; i < N; i++)
//	{
//		PosAy(ay, i) = i * 10;
//	}
//
//	for (int i = 0; i < N; i++)
//	{
//		cout << PosAy(ay, i) << " ";
//	}
//	cout << endl;
//	return 0;
//}


// 如果函数返回时，出了函数作用域，如果返回对象还在(没有还给系统)
// 则可以使用引用返回，如果已经还给系统了，则必须使用传值返回
// 如果使用引用返回，结果是未定义的
//int& Add(int x, int y)
//{
//	int z = x + y;
//	return z;
//}
//
//int main()
//{
//	int& ret = Add(1, 2);
//	Add(3, 4);
//	cout << ret << endl;
//	cout << ret << endl;
//	return 0;
//}


//struct A
//{
//	int a[10000];
//};

//void Testfunc1(A a) {}
//
//void Testfunc2(A& a){}
//
//void TestRefAndValue()
//{
//	A a;
//	// 以值作为函数参数
//	size_t begin1 = clock();
//	for (int i = 0; i < 10000; i++)
//	{
//		Testfunc1(a);
//	}
//	size_t end1 = clock();
//
//	// 以引用作为函数参数
//	size_t begin2 = clock();
//	for (int i = 0; i < 10000; i++)
//	{
//		Testfunc2(a);
//	}
//	size_t end2 = clock();
//
//	// 计算两个函数运行结束后时间
//	cout << "Testfunc1(A)-time: " << end1 - begin1 << endl;
//	cout << "Testfunc2(A&)-time: " << end2 - begin2 << endl;
//}

//A a;
//
//A Testfunc1() { return a; }
//
//A& Testfunc2() { return a; }
//
//void TestReturnByRefOrValue()
//{
//	// 以值作为返回值
//	size_t begin1 = clock();
//	for (int i = 0; i < 10000; i++)
//	{
//		Testfunc1();
//	}
//	size_t end1 = clock();
//
//	// 以引用作为返回值
//	size_t begin2 = clock();
//	for (int i = 0; i < 10000; i++)
//	{
//		Testfunc2();
//	}
//	size_t end2 = clock();
//
//	// 计算两个函数运行结束后时间
//	cout << "Testfunc1(A)-time: " << end1 - begin1 << endl;
//	cout << "Testfunc2(A&)-time: " << end2 - begin2 << endl;
//}
//
//
//int main()
//{
//	//TestRefAndValue();
//	TestReturnByRefOrValue();
//	return 0;
//}


//int main()
//{
//	int a = 9;
//	int& b = a;
//
//	// 指针和引用，赋值/初始化 权限可以缩小，但是不能放大
//	// 权限放大
//	/*const int c = 2;
//	int& d = c;*/
//
//	/*const int* p1 = NULL;
//	int*& p2 = p1;*/
//
//	// 权限保持
//	/*const int c = 2;
//	const int& d = c;
//
//	const int* p1 = NULL;
//	const int*& p2 = p1;*/
//
//	// 权限缩小
//	int c = 2;
//	const int& d = c;
//
//	int* p1 = NULL;
//	const int* p2 = p1;
//	return 0;
//}


// C++推荐
// const和enum替代宏常量
// inline替代宏函数

// 宏缺点
// 1、不能调试
// 2、没有类型安全的检查
// 3、有些场景下非常复杂

// 编译阶段，会用函数体替换函数调用
// inline对于编译器而言只是一个建议，不同编译器关于inline实现可能不同
// 函数规模较小，不是递归，频繁调用的采用inline修饰

int main()
{
	return 0;
}