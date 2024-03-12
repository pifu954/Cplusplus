#include <iostream>


//int a = 0;
//void func()
//{
//	int a = 2;
//	std::cout << ::a << std::endl; // ::域作用限定符
//	std::cout << a << std::endl;
//}
//
//int main()
//{
//	func();
//	return 0;
//}


//int main()
//{
//	printf("Hello World\n");
//	std::cout << "Hello World" << std::endl;
//	return 0;
//}


#include "List.h"
#include "Queue.h"

//int main()
//{
//	struct A::Node node1;
//	struct B::Node node2;
//
//	A::min++;
//	B::min++;
//	return 0;
//}

// 实际开发的项目工程
// 1.指定命名空间访问
// 2.全局展开，一般情况下，不建议全局展开
 
// 小的程序，日常练习，不太会出现冲突
// 3.部分展开

// 常用展开
using std::cout;
using std::endl;
using std::cin;

//int main()
//{
//	// << 流插入
//	cout << 1111 << endl;
//
//	int i = 1;
//	std::cin >> i;
//	return 0;
//}


//int main()
//{
//	int n;
//	cin >> n;
//	double* a = (double*)malloc(sizeof(double) * n);
//	if (a == NULL)
//	{
//		perror("malloc fail");
//		exit(-1);
//	}
//	// 自动识别类型
//	for (int i = 0; i < n; i++)
//	{
//		cin >> a[i];
//	}
//
//	for (int i = 0; i < n; i++)
//	{
//		cout << a[i] << endl;
//	}
//
//	char name[10] = "张三";
//	int age = 18;
//
//	cout << "姓名：" << name << endl;
//	cout << "年龄：" << age << endl;
//
//	return 0;
//}


// 缺省参数
//void func(int a = 0)
//{
//	cout << a << endl;
//}

// 全缺省
//void func(int a = 10, int b = 20, int c = 30)
//{
//	cout << "a = " << a << endl;
//	cout << "b = " << b << endl;
//	cout << "c = " << c << endl;
//	cout << endl;
//}

// 半缺省
// 必须从右往左连续缺省
//void func(int a, int b = 20, int c = 30)
//{
//	cout << "a = " << a << endl;
//	cout << "b = " << b << endl;
//	cout << "c = " << c << endl;
//	cout << endl;
//}
//
//int main()
//{
//	// 使用缺省值，必须从右往左连续使用
//	func(1, 2, 3);
//	func(1, 2);
//	func(1);
//	//func();
//	return 0;
//}


struct Stack
{
	int* a;
	int top;
	int capacity;
};

void StackInit(struct Stack* ps, int defaultCapacity = 4)
{
	ps->a = (int*)malloc(sizeof(int) * defaultCapacity);
	if (ps->a == NULL)
	{
		perror("malloc fail");
		exit(-1);
	}
	ps->top = 0;
	ps->capacity = 0;
}


int main()
{
	Stack st1; // 已知最多要存100个数
	StackInit(&st1, 100);

	Stack st2;
	StackInit(&st2); // 不确定存储多少数据
	return 0;
}