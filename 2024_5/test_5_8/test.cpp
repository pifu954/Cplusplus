#include <iostream>
#include <map>
using namespace std;


// 单例
// 饿汉模式：提前(main函数启动时)创建好对象
// 优点：实现简单
// 缺点：可能会导致进程启动慢，如果两个单例有先后启动顺序，饿汉模式无法控制 
class A
{
public:
	static A* GetInstance()
	{
		return &_inst;
	}

	void Insert(const string& key, const string& value)
	{
		_dict[key] = value;
	}

	void Print()
	{
		for (auto& kv : _dict)
		{
			cout << kv.first << ":" << kv.second << endl;
		}
		cout << endl;
	}
	
private:
	A()
	{}

	A(const A& a) = delete;
	A& operator=(const A& a) = delete;

	map<string, string> _dict;

	static A _inst;
};

A A::_inst;

// 懒汉模式：在第一次使用时创建(现用现做)
// todo：线程安全问题
// new的懒汉对象一般不需要释放对象，进程正常结束会释放资源
// 如果需要做一些动作，比如持久化，那么可以利用gc类的static对象完成
class B
{
public:
	static B* GetInstance()
	{
		if (_inst == nullptr)
		{
			_inst = new B;
		}

		return _inst;
	}

	void Insert(const string& key, const string& value)
	{
		_dict[key] = value;
	}

	void Print()
	{
		for (auto& kv : _dict)
		{
			cout << kv.first << ":" << kv.second << endl;
		}
		cout << endl;
	}

	static void DelInstace()
	{
		if (_inst)
		{
			delete _inst;
			_inst = nullptr;
		}
	}

private:
	B()
	{}

	~B()
	{
		// 持久化：要求把数据写入文件
		cout << "数据已写入文件" << endl;
	}

	B(const B& a) = delete;
	B& operator=(const B& a) = delete;

	map<string, string> _dict;

	static B* _inst;

	class gc
	{
	public:
		~gc()
		{
			DelInstace();
		}
	};

	static gc _gc;
};

B* B::_inst = nullptr;
B::gc B::_gc;

//int main()
//{
//	/*A::GetInstance()->Insert("parameter", "参数");
//	A::GetInstance()->Insert("dynamic", "动态");
//	A::GetInstance()->Insert("according", "根据");
//	A::GetInstance()->Print();*/
//
//	/*A copy(*A::GetInstance());
//	copy.Print();
//
//	copy.Insert("mutable", "可变的");
//	copy.Print();
//
//	*A::GetInstance() = *A::GetInstance();
//	A::GetInstance();*/
//
//	B::GetInstance()->Insert("resouce", "资源");
//	B::GetInstance()->Insert("acquisition", "收购");
//	B::GetInstance()->Insert("with", "具有");
//	B::GetInstance()->Print();
//
//	return 0;
//}


//int main()
//{
//	cerr << "cerr" << endl;
//	clog << "clog" << endl;
//
//	cout.put(64) << endl;
//
//	string s;
//	// （bool 整型 指针）可以作为判断条件
//	// istream& operator>>(istream& is, string& str)
//	//while (cin >> s)
//	while(operator>>(cin, s))
//	{
//		cout << s << endl;
//	}
//
//	return 0;
//}

// 类型转换
// 1、内置类型之间，相似类型可以转换
// 2、构造函数，其他类型转换成自定义类型
//	  自定义类型 -> 自定义类型	内置类型 -> 自定义类型
// 3、opeartor type()	自定义类型 -> 内置类型
class Y
{
public:
	Y(int x = 0)
	{}
};

class X
{
public:
	X(Y y)
	{}
};

class C
{
public:
	operator int()
	{
		return 5;
	}
};

int main()
{
	int i = 3;
	int* p = (int*)i;

	cout << i << endl;
	cout << p << endl;

	// 内置类型 -> 自定义类型
	Y y(i);
	// 自定义类型 -> 自定义类型
	X x(y);
	// 自定义类型 -> 内置类型
	C c;
	int d = c;
	cout << d << endl;

	return 0;
}