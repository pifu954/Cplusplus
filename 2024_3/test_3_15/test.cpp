#include <iostream>
#include "Stack.h"
using namespace std;
//#include "Func.h"


//int main()
//{
//	// inline不建议声明和定义分离，分离会导致链接错误
//	// inline被展开，没有函数地址，链接时找不到函数地址会出错
//	Func();
//	Func(10);
//	return 0;
//}


//int main()
//{
//	int a = 0;
//	auto b = a;
//	auto c = &a;
//	auto& d = a;
//	//auto* e = a; // auto*代表必须是个指针，右值应是一个指针
//	cout << typeid(b).name() << endl; // 查看变量类型
//	cout << typeid(c).name() << endl;
//
//	// auto实际价值 简化代码，类型很长时，可以考虑自动推导
//	return 0;
//}


//int main()
//{
//	int Array[] = { 1,2,3,4,5,6,7,8,9 };
//	for (int i = 0; i < sizeof(Array) / sizeof(int); i++)
//	{
//		cout << Array[i] << " ";
//	}
//	cout << endl;
//	// 范围for -- 语法糖
//	// 自动依次取数组中数据赋值给e对象，自动判断结束
//	for (auto& e : Array)
//	{
//		e *= 10;
//		cout << e << " ";
//	}
//	cout << endl;
//	for (auto x : Array)
//	{
//		cout << x << " ";
//	}
//	cout << endl;
//	return 0;
//}


//void TestAuto()
//{
//	auto a = 0, b = 1;
//	auto c = 3, d = 4.0;
//  // auto可以一行定义多个变量，但是这些变量类型要相同
//	// auto只会对第一个变量推导类型，用推导出的类型定义其他变量
//}


//void func(int)
//{
//	cout << "func(int)" << endl;
//}
//
//void func(int*)
//{
//	cout << "func(int*)" << endl;
//}
//
//int main()
//{
//	func(0);
//	func(NULL); // C++中NULL被定义为整数0
//	int* p1 = nullptr;
//	func(p1);
//	return 0;
//}


// C++兼容C结构体用法
//typedef struct ListNode
//{
//	struct ListNode* next;
//	int val;
//}LTNode;
//// C语言中struct ListNode是结构体类型
//// C++把结构体升级成了类
//typedef struct ListNode
//{
//	ListNode* next;
//	int val;
//}LTNode;


//class Data
//{
//public:
//	void Init(int year, int mouth, int day)
//	{
//		_year = year;
//		_mouth = mouth;
//		_day = day;
//	}
//
//private:
//	int _year;
//	int _mouth;
//	int _day;
//};
//
//
//int main()
//{
//	Stack st;
//	st.Init();
//	st.Push(1);
//	st.Push(2);
//	st.Push(3);
//
//	Data d1;
//	d1.Init(2024, 3, 15);
//
//	return 0;
//}


// 类中既有成员函数，也有成员对象
//class A1
//{
//public:
//	void func1(){}
//private:
//	int _a;
//};
//
//// 类中仅有成员函数
//class A2
//{
//public:
//	void func2(){}
//};
//
//// 类中什么也没有 -- 空类
//class A3
//{};
//
//// 类 -- 房屋设计图
//class Data
//{
//public:
//	void Init(int year, int mouth, int day) // 定义
//	{
//		_year = year;
//		_mouth = mouth;
//		_day = day;
//	}
//
////private:
//	int _year; // 声明
//	int _mouth;
//	int _day;
//};
//
//
//int main()
//{
//	// 类对象实例化 -- 开辟空间
//	// 实例化 -- 按照设计图建造房屋
//	Data d1;
//	Data d2;
//
//	// 成员变量在对象中，成员函数不在
//	// 每个对象成员变量是不一样的，需要独立存储
//	// 每个对象调用函数是一样的，放到共享公共区域（代码段）
//	d1.Init(2024, 3, 15);
//	d1._year++;
//
//	d2.Init(2023, 3, 15);
//	d2._year++;
//
//	cout << sizeof(d1) << endl;
//
//	// 大小是1，这1byte不存储有效数据
//	// 占位，标识对象实例化定义出来了
//	A2 a2;
//	A3 a3;
//
//	cout << &a2 << endl;
//	cout << &a3 << endl;
//	cout << sizeof(a2) << endl;
//	cout << sizeof(a3) << endl;
//
//	return 0;
//}


class Data
{
public:
	//void Init(Data* this, int year, int mouth, int day) // 定义
	//{
	//	cout << this << endl;
	//	this->_year = year;
	//	this->_mouth = mouth;
	//	this->_day = day;
	//}
	// 编译器编译时自动压入一个this指针
	void Init(int year, int mouth, int day) // 定义
	{
		cout << this << endl;
		_year = year;
		_mouth = mouth;
		_day = day;
	}

	void func()
	{
		cout << "func()" << endl;
	}

private:
	int _year; // 声明
	int _mouth;
	int _day;
};


// 1、this存在哪里？ -- 栈，因为它是隐含形参 / vs下面是通过ecx寄存器
// 2、空指针问题
int main()
{
	Data d1;
	Data d2;
	d1.Init(2000, 1, 1);
	d2.Init(2022, 1, 1);

	// 编译报错		正常运行	运行崩溃
	Data* ptr = nullptr;
	ptr->func(); // 正常运行
	ptr->Init(2000, 1, 1); // 运行崩溃
	(*ptr).func(); // 正常运行
	// 正常运行是因为ptr虽然是空指针
	// 但是只是通过ptr找到了存在于公共区域的函数调用

	// 运行崩溃是因为调用函数时用到了对象中的成员变量
	// 需要解引用，但是ptr却是个空指针
	return 0;
}