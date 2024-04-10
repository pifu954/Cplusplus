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


// 155. 最小栈
class MinStack {
public:
    MinStack() {

    }

    void push(int val) {
        st.push(val);
        if (v.empty())
            v.push_back(val);
        else if (!v.empty() && v.back() >= val)
            v.push_back(val);
    }

    void pop() {
        if (st.top() == v.back())
        {
            v.pop_back();
        }
        st.pop();
    }

    int top() {
        return st.top();
    }

    int getMin() {
        return v.back();
    }

    stack<int> st;
    vector<int> v;
};

int main()
{
    MinStack* minStack = new MinStack();
    minStack->push(-2);
    minStack->push(0);
    minStack->push(-3);
    cout << minStack->getMin() << endl;
    minStack->pop();
    minStack->top();
    cout << minStack->getMin() << endl;;
}