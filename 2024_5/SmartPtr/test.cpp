#define _CRT_SECURE_NO_WARNINGS 1

#include <iostream>
#include <functional>
using namespace std;

#include "SmartPtr.h"


void testSmartPtr1()
{
	Smart_Ptr<int> sp1(new int);
	Smart_Ptr<pair<string, int>> sp2(new pair<string, int>("yyyy", 0));
	sp2->first += 'x';
	sp2->second += 5;
	cout << sp2->first << "  " << sp2->second << endl;
}

void testSmartPtr2()
{
	Smart_Ptr<int> sp1 = new int;
	Smart_Ptr<int> sp2(sp1);
}

void testAutoPtr1()
{
	ykh::auto_ptr<int> ap1 = new int(1);
	ykh::auto_ptr<int> ap2(ap1);
}

void testUniquePtr1()
{
	ykh::unique_ptr<int> up1 = new int(1);
	//ykh::unique_ptr<int> up2(up1);
}

void testSharedPtr1()
{
	ykh::shared_ptr<pair<string, int>> sp1(new pair<string, int>("aaaaaaa", 5));
	ykh::shared_ptr<pair<string, int>> sp2(sp1);

	ykh::shared_ptr<pair<string, int>> sp3 = new pair<string, int>("qqqqq", 4);
	sp3 = sp3;
	cout << sp3->first << endl;
}

struct ListNode
{
	int val;
	ykh::weak_ptr<ListNode> next;
	ykh::weak_ptr<ListNode> prev;

	~ListNode()
	{
		cout << "~ListNode()" << endl;
	}
};

void testSharedPtr2()
{
	ykh::shared_ptr<ListNode> n1 = new ListNode;
	ykh::shared_ptr<ListNode> n2 = new ListNode;
	cout << n1.use_count() << endl;
	cout << n2.use_count() << endl;

	// 循环引用
	n1->next = n2;
	n2->prev = n1;
	cout << n1.use_count() << endl;
	cout << n2.use_count() << endl;
}

template<class T>
struct DelArray
{
	void operator()(T* ptr)
	{
		delete[] ptr;
	}
};

void testSharedPtr3()
{
	// 定制删除器
	ykh::shared_ptr<ListNode> sp1 = { new ListNode[10], DelArray<ListNode>() };
	ykh::shared_ptr<ListNode> sp2(new ListNode[10], [](ListNode* ptr) {delete[] ptr; });
	ykh::shared_ptr<FILE> sp3(fopen("test.cpp", "r"), [](FILE* ptr) {fclose(ptr); });

	ykh::shared_ptr<ListNode> sp4(new ListNode);
}

//int main()
//{
//	//testSmartPtr2();
//
//	//testAutoPtr1();
//
//	//testUniquePtr1();
//
//	testSharedPtr3();
//
//	return 0;
//}


// 设计一个类，只能在堆上创建对象
class HeapOnly
{
public:
	/*static void Destroy(HeapOnly* ptr)
	{
		delete ptr;
	}*/

	static HeapOnly* CreateObj()
	{
		return new HeapOnly;
	}

	HeapOnly(const HeapOnly& hp) = delete;

private:
	// 方案一：析构函数私有化
	// 方案二：构造函数私有化
	/*~HeapOnly()
	{
		cout << "~HeapOnly()" << endl;
	}*/
	HeapOnly()
	{
		cout << "HeapOnly()" << endl;
	}
};

//int main()
//{
//	//HeapOnly hp1;
//	//HeapOnly* hp2 = new HeapOnly;
//	//HeapOnly::Destroy(hp2);
//	HeapOnly* hp3 = HeapOnly::CreateObj();
//	HeapOnly hp4(hp3);
//
//	return 0;
//}


// 设计一个类，只能在栈上创建对象
class StackOnly
{
public:
	static StackOnly CreateObj()
	{
		StackOnly obj;
		return obj;
	}

	void* operator new(size_t size) = delete;

private:
	StackOnly()
	{
		cout << "StackOnly()" << endl;
	}
};

//int main()
//{
//	StackOnly st1 = StackOnly::CreateObj();
//	StackOnly st2(st1);
//	//StackOnly st3 = new StackOnly;
//
//	return 0;
//}


//int main()
//{
//	// 意义相似的类型用static_cast
//	double d = 6.6;
//	int i = static_cast<int>(d);
//	cout << i << endl;
//
//	// 有一定的关联，但是意义不相似的类型用reinterpret_cast
//	int* p = reinterpret_cast<int*>(i);
//	cout << p << endl;
//
//	return 0;
//}

//int main()
//{
//	volatile const int a = 5;
//	//int* p = const_cast<int*>(&a);
//	int* p = (int*)&a;
//	*p = 7;
//
//	cout << a << endl;
//	cout << *p << endl;
//
//	printf("%p\n", &a);
//	cout << p << endl;
//
//	return 0;
//}


class A
{
public:
	virtual void func(){}

	int _a = 1;
};

class B : public A
{
public:
	int _b = 2;
};

//void func(A* pa)
//{
//	// 直接进行向下转换是不安全的
//	// 如果pa是指向基类的对象，存在越界问题
//	B* ptr = (B*)pa;
//
//	ptr->_a++;
//	ptr->_b++;
//}

void func(A* pa)
{
	B* ptr = dynamic_cast<B*>(pa);
	if (ptr)
	{
		ptr->_a++;
		ptr->_b++;
	}
	else
	{
		cout << "转换失败" << endl;
	}
}

int main()
{
	A a;
	B b;

	// 向下转换规则：父类对象不能转换成子类对象，但是父类指针和引用可以转换成子类指针和引用
	func(&a);
	func(&b);

	cout << "b:_a->" << b._a << endl;
	cout << "b:_b->" << b._b << endl;

	return 0;
}