#include <iostream>
#include <stack>
#include <vector>
using namespace std;


//class Base
//{
//public:
//	Base()
//		:_b(9)
//	{
//		++_b;
//	}
//
//	virtual void func1()
//	{
//		cout << "Base::Func1()" << endl;
//	}
//
//	virtual void func2()
//	{
//		cout << "Base::Func2()" << endl;
//	}
//
//	void func3()
//	{
//		cout << "Base::Func2()" << endl;
//	}
//
//private:
//	int _b = 1;
//};
//
//class Derive : public Base
//{
//public:
//	virtual void func1()
//	{
//		cout << "Derive::Func1()" << endl;
//	}
//
//	virtual void func4()
//	{
//		cout << "Derive::Func4()" << endl;
//	}
//
//private:
//	int _d = 2;
//};

// 用程序打印虚表
// 虚函数表本质是一个存虚函数指针的指针数组，一般情况这个数组最后放了一个nullptr
// vs系列编译器，g++没有
//typedef void(*VF_Ptr)();
//void PrintVFTable(VF_Ptr* table)
//{
//	for (int i = 0; table[i] != nullptr; ++i)
//	{
//		printf("[%d]：%p\n", i, table[i]);
//	}
//	cout << endl;
//}

//int main()
//{
//	Base b;
//	Derive d;
//
//	/*PrintVFTable((VF_Ptr*)(*(long long*)&b));
//	PrintVFTable((VF_Ptr*)(*(long long*)&d));*/
//
//	PrintVFTable(*(VF_Ptr**)&b);
//	PrintVFTable(*(VF_Ptr**)&d);
//
//	return 0;
//}

// 虚表是是么阶段产生的？			-- 编译
// 对象中虚表指针什么时候初始化的？ -- 构造函数的初始化列表
// 虚表存在哪里？					-- 代码段(常量区)

//int main()
//{
//	Base b;
//	Derive d;
//
//	int x = 10;
//	static int y = 20;
//	int* z = new int;
//	const char* p = "yyyyyyyyyyyyy";
//
//	printf("栈对象：%p\n", &x);
//	printf("堆对象：%p\n", z);
//	printf("静态区(数据段)对象：%p\n", &y);
//	printf("常量区(代码段)对象：%p\n", p);
//	printf("b对象虚表：%p\n", *((long long*)&b));
//	printf("d对象虚表：%p\n", *((long long*)&d));
//
//	return 0;
//}


//class Base1
//{
//public:
//	virtual void func1() { cout << "Base1::func1()" << endl; }
//	virtual void func2() { cout << "Base1::func2()" << endl; }
//
//private:
//	int _b1 = 1;
//};
//
//class Base2
//{
//public:
//	virtual void func1() { cout << "Base2::func1()" << endl; }
//	virtual void func2() { cout << "Base2::func2()" << endl; }
//
//private:
//	int _b2 = 2;
//};
//
//class Derive : public Base1, public Base2
//{
//public:
//	virtual void func1() { cout << "Derive::func1()" << endl; }
//	virtual void func3() { cout << "Derive::func3()" << endl; }
//
//private:
//	int _d = 3;
//};
//
//typedef void(*VF_Ptr)();
//void PrintVFTable(VF_Ptr* table)
//{
//	for (int i = 0; table[i] != nullptr; ++i)
//	{
//		printf("[%d]：%p->", i, table[i]);
//		VF_Ptr f = table[i];
//		f();
//	}
//	cout << endl;
//}
//
//int main()
//{
//	Derive d;
//	
//	PrintVFTable((VF_Ptr*)(*(long long*)&d));
//
//	Base1* b1 = &d;
//	PrintVFTable((VF_Ptr*)(*(long long*)b1));
//
//	//PrintVFTable((VF_Ptr*)(*(long long*)((char*)&d + sizeof(Base1))));
//	Base2* b2 = &d;
//	PrintVFTable((VF_Ptr*)(*(long long*)b2));
//
//	return 0;
//}


// 1、什么是多态？ 
//	静态多态(编译时，一般指函数重载)和动态多态(运行时在虚表中找)
// 3、多态的实现原理？ 
//	静态多态是由函数名修饰规则实现
// 4、inline函数可以是虚函数吗？
//	可以，inline只是给编译器的一个建议，编译器会忽略inline属性，因为虚函数要存放到虚表中
// 5、静态成员可以是虚函数吗？
//	不行，虚函数本质上是为了实现多态而出现的，静态成员函数可以通过类型来调用，而不用经过虚表
// 6、构造函数可以是虚函数吗？
//	不可以，派生类的构造函数必须显式调用父类构造函数，类似的还有拷贝构造函数、赋值重载
//	虚函数需要通过虚表实现，虚表指针初始化需要通过拷贝构造初始化列表，拷贝构造是虚函数的话，二者会形成一个"鸡生蛋，蛋生鸡"的问题
// 7、析构函数可以是虚函数吗？
//	可以，建议把基类的析构函数定义成析构函数
// 8、对象访问普通函数快还是虚函数更快？
//	如果是普通对象，是一样快的。如果是指针对象或是引用对象，则调用普通的函数更快，因为只要满足多态的条件，运行时调用虚函数要到虚表中区查找
// 
class A
{
public:
	inline virtual void func1()
	{
		cout << "func1()" << endl;
	}

	// 报错
	/*virtual static void func2()
	{
		cout << "func2()" << endl;
	}*/
};

int main()
{
	A aa;
	aa.func1();

	return 0;
}


////////////////////////////////////////////////////////////////////////////////
// 155. 最小栈
//class MinStack {
//public:
//    MinStack() {
//
//    }
//
//    void push(int val) {
//        st.push(val);
//        if (v.empty())
//            v.push_back(val);
//        else if (!v.empty() && v.back() >= val)
//            v.push_back(val);
//    }
//
//    void pop() {
//        if (st.top() == v.back())
//        {
//            v.pop_back();
//        }
//        st.pop();
//    }
//
//    int top() {
//        return st.top();
//    }
//
//    int getMin() {
//        return v.back();
//    }
//
//    stack<int> st;
//    vector<int> v;
//};
//
//int main()
//{
//    MinStack* minStack = new MinStack();
//    minStack->push(-2);
//    minStack->push(0);
//    minStack->push(-3);
//    cout << minStack->getMin() << endl;
//    minStack->pop();
//    minStack->top();
//    cout << minStack->getMin() << endl;;
//}