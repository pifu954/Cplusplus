#include <iostream>
using namespace std;


//int main()
//{
//	int* p1 = new int; // 不会初始化
//	int* p3 = new int(10); // 申请一个int，初始化为10
//	int* p4 = new int[10]; // 申请10个int的数组
//	int* p5 = new int[10] {1, 2, 3, 4}; // 申请10个int的数组，初始化前四个，后面为0
//
//	int* p2 = (int*)malloc(sizeof(int));
//	if (p2 == nullptr)
//	{
//		perror("malloc fail");
//		exit(-1);
//	}
//
//	return 0;
//}

class A
{
public:
	A(int a = 1)
		:_a(a)
	{
		cout << "A(int a): " << this << endl;
		_a = a;
	}

	~A()
	{
		cout << "~A()" << this << endl;
	}

private:
	int _a;
};

//class Stack
//{
//public:
//	Stack(int capacity = 4)
//	{
//		cout << "Stack()" << endl;
//		_a = new int[capacity];
//		_size = 0;
//		_capacity = capacity;
//	}
//
//	~Stack()
//	{
//		cout << "~Stack()" << endl;
//		delete[] _a;
//		_size = _capacity = 0;
//	}
//
//private:
//	int* _a;
//	int _size;
//	int _capacity;
//};

// new 和 delete 是用户进行动态内存申请和释放的操作符，operator new 和 operator delete 是系统提供的全局函数
// new 在底层调用 operator new 全局函数来申请空间，delete 在底层调用 operator delete 全局函数来释放空间
// operator new:该函数实际通过malloc来申请空间，当malloc申请空间成功时直接返回
// 申请空间失败时，尝试执行空间不足应对措施，如果改应对措施用户设置，则继续申请，否则抛异常
// operator delete:该函数最终是通过free释放空间的

//int main()
//{
//	// new/delete 和 malloc/free 最大区别是 new/delete 对于自定义类型除了开辟空间还会调用构造函数和析构函数
//	A* p1 = new A(1);
//	A* p2 = (A*)malloc(sizeof(A));
//	delete p1;
//	free(p2);
//
//	// 内置类型几乎是一样的
//	int* p3 = new int(10);
//	int* p4 = (int*)malloc(sizeof(int));
//	delete p3;
//	free(p4);
//	/*delete p4;
//	free(p3);*/
//
//	A* p5 = new A[10]{ 0 };
//	A* p6 = (A*)malloc(sizeof(A) * 10);
//	/*free(p5);
//	delete[] p6;*/
//	delete[] p5;
//	free(p6);
//
//	return 0;
//}

// (new/delete) / (new[]/delete[]) / ((malloc/calloc/realloc)/free)匹配使用，不要交叉，否则结果是不确定
//int main()
//{
//	// 申请空间 operator new ---> 封装malloc
//	// 调用构造函数
//	A* p1 = new A(1);
//	// 先调用析构函数，再使用operator delete释放p1指向的空间
//	delete p1;
//
//	// 申请空间 operator new[] ---> operator new ---> 封装malloc
//	// 调用10次构造函数
//	A* p2 = new A[10]{ 0 };
//	// 先调用10次析构函数，再使用operator delete[]释放p2指向的空间
//	delete[] p2;
//
//	A* p3 = new A(1);
//	free(p3); // 少调用一次析构函数，不会造成影响
//
//	Stack st; // 实例化调用构造函数，生命周期结束调用析构函数，不会造成内存泄漏
//
//	Stack* pst = new Stack; 
//	delete pst;
//	// 在堆上开辟了一个Stack类型的变量，Stack被开辟出来时会调用构造函数开辟私有成员_a所需空间
//	// 程序运行结束需要先析构_a所指向的空间，在释放pst指向的空间，free释放会造成内存泄漏
//	//free(pst); 
//
//	// 结论: new/malloc 系列 有底层实现机制有关联交叉，不匹配使用，可能有问题，可能没问题，建议一定匹配使用
//
//	A* p4 = new A[10];
//	//delete p4;
//	//free(p4);
//	delete[] p4;
//
//	return 0;
//}

// 定位new表达式是在已分配的原始内存空间中调用构造函数初始化一个对象
// 使用格式:new(palce address)type 或者 new(palce address)type(initializer-list)
// palce address必须是一个指针，initializer-list是类型的初始化列表
//int main()
//{
//	A a;
//
//	A* aa = (A*)malloc(sizeof(A));
//	if (aa == nullptr)
//	{
//		perror("malloc fail");
//	}
//	// 对一块已有的空间初始化 -- 定位new
//	new(aa)A(10);
//	aa->~A();
//	free(aa);
//
//	return 0;
//}

// 泛式编程 -- 模板
//template<class T>
//void Swap(T& a, T& b)
//{
//	T tmp = a;
//	a = b;
//	b = tmp;
//}
//
//int main()
//{
//	int a1 = 10, a2 = 20;
//	double d1 = 10.11, d2 = 20.22;
//	cout << a1 << " " << a2 << endl;
//	cout << d1 << " " << d2 << endl;
//
//	swap(a1, a2);
//	cout << a1 << " " << a2 << endl;
//	swap(d1, d2);
//	cout << d1 << " " << d2 << endl;
//
//	return 0;
//}

//template<class T>
//T Add(const T& left, const T& right)
//{
//	return left + right;
//}
//
//int main()
//{
//	int a1 = 10, a2 = 20;
//	double d1 = 10.11, d2 = 20.22;
//	// 隐式实例化，实参传递给形参，编译器自动推演模板类型
//	cout << Add(a1, a2) << endl;
//	cout << Add(d1, d2) << endl;
//	// 显式实例化
//	cout << Add<int>(a1, a2) << endl;
//
//	return 0;
//}

template<typename T>
class Stack
{
public:
	Stack(int capacity = 4)
	{
		_a = new T[capacity];
		_size = 0;
		_capacity = capacity;
	}

	~Stack()
	{
		delete[] _a;
		_size = _capacity = 0;
	}

private:
	T* _a;
	int _size;
	int _capacity;
};

int main()
{
	Stack<int> st1; // int
	Stack<double> st2; // double
	return 0;
}
