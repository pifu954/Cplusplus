#include <iostream>
using namespace std;


// 1、静态成员为所有成员所共享，不属于某个具体的对象，存放在静态区
// 2、静态成员变量必须在类外定义，定义时不添加static关键字，类中只是声明
// 3、类静态成员即可用 类名::静态成员 或者 对象::静态成员来访问
// 4、静态成员函数没有隐藏的this指针，不能访问任何非静态成员
// 5、静态成员也是类的成员，受public、protected、private访问限定符的限制
//class A
//{
//public:
//	explicit A(int a) // 针对单个参数的构造函数，阻止隐式转换的发生
//		: _a1(a)
//	{
//		cout << "A(int a)" << endl;
//	}
//
//	A(int a1, int a2)
//		: _a1(a1)
//		, _a2(a2)
//	{
//
//	}
//
//	A(const A& aa)
//		:_a1(aa._a1)
//	{
//		cout << "A(const A& aa)" << endl;
//	}
//
//	~A()
//	{
//		cout << "~A()" << endl;
//	}
//
//private:
//	int _a1;
//	int _a2;
//};
//
//int main()
//{
//	// 单参数构造函数 C++98
//	A a1(1); // 构造函数
//	//A a2 = 1; // 隐式类型转换  构造+拷贝+优化 --> 构造
//	//const A& aa = 2;
//
//	// 多参数构造函数 C++11
//	A aa1(1, 1);
//	A aa2 = { 1, 1 };
//	const A& aa3 = { 1,1 };
//
//	return 0;
//}

// 实现一个类，计算程序中创建了多少个对象
//class A
//{
//public:
//	A(int a = 0)
//		:_a(a)
//	{
//		++_count;
//	}
//
//	A(const A& aa)
//		:_a(aa._a)
//	{
//		++_count;
//	}
//
//	// 静态成员函数 -- 没有this指针
//	static int GetCount()
//	{
//		// ++_a;  // 不能访问非静态成员
//		return _count;
//	}
//
//private:
//	// 不属于某个对象，属于所有对象，属于所有类
//	static int _count; // 声明
//	int _a;
//};
//
//int A::_count = 0; // 定义初始化
//
//void func(A a)
//{
//	
//}
//
//int main()
//{
//	A a1;
//	A a2(a1);
//	A a3 = 1;
//	A a4[10];
//
//	//cout << a1.GetCount() << endl;
//	cout << A::GetCount() << endl;
//
//	return 0;
//}

// JZ64 求1+2+3+...+n
//class Sum
//{
//public:
//    Sum()
//    {
//        _sum += _i;
//        ++_i;
//    }
//
//    static int GetSum()
//    {
//        return _sum;
//    }
//
//private:
//    static int _i;
//    static int _sum;
//};
//
//int Sum::_i = 1;
//int Sum::_sum = 0;
//
//class Solution
//{
//public:
//    int Sum_Solution(int n)
//    {
//        Sum* a = new Sum[n];
//        return Sum::GetSum();
//    }
//
//    ~Solution()
//    {
//        cout << "~Solution()" << endl;
//    }
//};
//
//int main()
//{
//    /*Solution s;
//    cout << s.Sum_Solution(20) << endl;*/
//    cout << Solution().Sum_Solution(10) << endl;
//
//    // 匿名对象，生命周期只在这一行
//    Solution();
//
//    return 0;
//}

// 友元分为友元函数和友元类
// 友元函数说明：
// 1、友元函数可以访问类的私有和保护成员，但不是类的成员函数
// 2、友元函数不能用const修饰
// 3、友元函数可以在类定义的任何地方声明，不受类访问限定符限制
// 4、一个函数可以是多个类的友元函数
// 5、友元函数的调用与普通函数的调用原理相同
//
// 友元类说明；
// 1、友元关系是单向的，不具有交换性
// * B声明是A的友元类，B可以访问A的私有成员变量，A不能访问B的
// 2、友元关系不能传递
// * 如果C是B的友元，B是A的友元，则不能说明C是A的友元
// 3、友元类不能继承
//


// 如果一个类定义在另一个类的内部，这个内部类就被叫做内部类
// 内部类是一个独立的类，它不属于外部类，更不能通过外部类的对象去访问内部类的成员
// 外部类对内部类没有任何优越的访问权限
// 内部类就是外部类的友元类
// 特性：
// 1、内部类可以定义在外部类的public、protected、private都是可以的
// 2、内部类可以直接访问外部类中的static成员，不需要外部类的对象/类名
// 3、sizeof(外部类)=外部类，和内部类没有任何关系
//
//class A
//{
//public:
//	void Print()
//	{
//		B::foo(*this);
//	}
//private:
//	// 内部类 -- 跟A是独立的，只是受A的类域限制
//	// B天生就是A的友元类
//	class B
//	{
//	public:
//		static void foo(const A& a)
//		{
//			cout << a._a << endl;
//			cout << a._n << endl;
//		}
//	private:
//		int _b;
//	};
//
//	static int _n;
//	int _a;
//};
//
//int A::_n = 1;
//
//int main()
//{
//	A a;
//	cout << sizeof(a) << endl;
//	
//	a.Print();
//	//A::B b;
//
//	return 0;
//}

class A
{
public:
	A(int a = 0)
		:_a(a)
	{
		cout << "A(int a)" << endl;
	}

	A(const A& aa)
		:_a(aa._a)
	{
		cout << "A(const A&)" << endl;
	}

	A& operator=(const A& aa)
	{
		cout << "A& operator=(A& aa)" << endl;
		if (this != &aa)
		{
			_a = aa._a;
		}
		return *this;
	}

	~A()
	{
		cout << "~A()" << endl;
	}

private:
	int _a;
};

void func1(A aa)
{

}

void func2(const A& aa)
{
	
}

A func3()
{
	A aa;
	return aa;
}

A func4()
{
	return A();
}

// 对象返回总结
// 1、接收返回值对象，尽量拷贝方式接收，不要赋值接收
// 2、函数中返回对象时，尽量返回匿名对象
//
// 函数传参总结
// 1、尽量使用const & 传参

int main()
{
	A aa1 = 1; // 构造+拷贝 --> 优化为构造
	func1(aa1);
	func1(2); // 构造+拷贝 --> 优化为构造
	func1(A(3)); // 构造+拷贝 --> 优化为构造
	cout << "---------------------------------------------" << endl;

	func2(aa1); // 无优化
	func2(2); // 无优化
	func2(A(3)); // 无优化

	cout << "---------------------------------------------" << endl;

	func3(); // 构造+拷贝 --> 优化为构造
	aa1 = func3(); // 构造+拷贝+赋值 --> 优化为构造+赋值
	A aa2 = func3(); // 构造+拷贝+拷贝 --> 优化为构造

	cout << "---------------------------------------------" << endl;

	func4(); // 构造+拷贝 --> 优化为构造

	return 0;
}