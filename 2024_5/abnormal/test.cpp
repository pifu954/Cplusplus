#include <iostream>
#include <Windows.h>
using namespace std;

// 1、异常是通过抛出对象而引发的，该对象的类型决定了应该激活哪个的catch的处理代码
//double Division(double len, double time)
//{
//	if (time == 0)
//	{
//		string str = "除0错误";
//		throw str;
//	}
//	else
//	{
//		return len / time;
//	}
//}
//
//void func()
//{
//	double len, time;
//	cin >> len >> time;
//	cout << Division(len, time) << endl;
//}
//
//int main()
//{
//	try
//	{
//		func();
//	}
//	catch (const char* str)
//	{
//		cout << "const char* str" << endl;
//	}
//	catch (const string& str)
//	{
//		cout << "const string& str" << endl;
//	}
//
//	return 0;
//}


// 2、被选中的处理代码是调用链中与该对象类型匹配且离抛出异常位置最近的那一个
// 3、抛出异常对象后，会生成一个异常对象的拷贝，因为抛出的异常对象可能是一个临时对象
// 所以会生成一个拷贝对象，这个拷贝的临时对象会被catch后销毁（这里的处理类似函数的传值返回）
//double Division(double len, double time)
//{
//	if (time == 0)
//	{
//		string str = "除0错误";
//		throw str;
//	}
//	else
//	{
//		return len / time;
//	}
//}
//
//void func()
//{
//	try
//	{
//		double len, time;
//		cin >> len >> time;
//		cout << Division(len, time) << endl;
//	}
//	catch (const string& str)
//	{
//		cout << "func()->const string& str" << endl;
//	}
//}
//
//int main()
//{
//	try
//	{
//		func();
//	}
//	catch (const string& str)
//	{
//		cout << "main()->const string& str" << endl;
//	}
//
//	return 0;
//}


// 4、catch(...)可以捕获任意类型的异常，问题是不知道异常错误是什么
//void f1()
//{
//	throw 1;
//}
//
//double Division(double len, double time)
//{
//	if (time == 0)
//	{
//		throw "除0错误";
//	}
//	else
//	{
//		return len / time;
//	}
//}
//
//void func()
//{
//	double len, time;
//	cin >> len >> time;
//	cout << Division(len, time) << endl;
//
//	f1();
//}
//
//int main()
//{
//	try
//	{
//		func();
//	}
//	catch (const char* str)
//	{
//		cout << "main()->const char* str" << endl;
//	}
//	catch (...)
//	{
//		cout << "未知异常" << endl;
//	}
//
//	return 0;
//}


// 5、实际抛出和捕获的匹配原则有个例外，并不都是类型完全匹配
// 可以抛出派生类对象，使用基类捕获，这个在实际中非常实用
// 服务器开发中通常使用的异常继承体系
class Exception
{
public:
	Exception(const string& errmsg, int id)
		:_errmsg(errmsg)
		, _id(id)
	{}

	virtual string what() const
	{
		return _errmsg;
	}
protected:
	string _errmsg; // 错误描述
	int _id;		// 错误编号
};

class SqlException : public Exception
{
public:
	SqlException(const string& errmsg, int id, const string& sql)
		:Exception(errmsg, id)
		, _sql(sql)
	{}

	virtual string what() const
	{
		string str = "SqlException:";
		str += _errmsg;
		str += "->";
		str += _sql;

		return str;
	}

private:
	const string _sql;
};

class CacheException : public Exception
{
public:
	CacheException(const string& errmsg, int id)
		:Exception(errmsg, id)
	{}

	virtual string what() const
	{
		string str = "CacheException:";
		str += _errmsg;
		return str;
	}
};

class HttpServerException : public Exception
{
public:
	HttpServerException(const string& errmsg, int id, const string& type)
		:Exception(errmsg, id)
		, _type(type)
	{}

	virtual string what() const
	{
		string str = "HttpServerException:";
		str += _type;
		str += ":";
		str += _errmsg;

		return str;
	}

private:
	const string _type;
};

void SQLMgr()
{
	srand(time(0));
	if (rand() % 7 == 0)
	{
		throw SqlException("权限不足", 100, "select * from name = '张三'");
	}

	//throw "xxxxxx";
}

void CacheMgr()
{
	srand(time(0));
	if (rand() % 5 == 0)
	{
		throw CacheException("权限不足", 100);
	}
	else if (rand() % 6 == 0)
	{
		throw CacheException("数据不存在", 101);
	}

	SQLMgr();
}

void HttpServer()
{
	// ...
	srand(time(0));
	if (rand() % 3 == 0)
	{
		throw HttpServerException("请求资源不存在", 100, "get");
	}
	else if (rand() % 4 == 0)
	{
		throw HttpServerException("权限不足", 101, "post");
	}

	CacheMgr();
}
//
//int main()
//{
//	while (1)
//	{
//		// 16：05继续
//		Sleep(500);
//
//		try {
//			HttpServer();
//		}
//		catch (const Exception& e) // 这里捕获父类对象就可以
//		{
//			// 多态
//			cout << e.what() << endl;
//		}
//		catch (...)
//		{
//			cout << "Unkown Exception" << endl;
//		}
//	}
//
//	return 0;
//}


//double Division(double len, double time)
//{
//	if (time == 0)
//	{
//		throw "除0错误";
//	}
//
//	return len / time;
//}
//
//// 此处如果发生除0错误抛出异常，arr不会被正常释放
//// 所以这里捕获异常不处理异常，而是交给外面出理，捕获异常再抛出
//void func()
//{
//	int* arr = new int[10];
//	// 异常安全问题
//	try
//	{
//		double len, time;
//		cin >> len >> time;
//		cout << Division(len, time) << endl;
//	}
//	/*catch (const char* errmsg)
//	{
//		cout << "delete[]:" << arr << endl;
//		delete[] arr;
//
//		throw errmsg;
//	}*/
//	catch (...)
//	{
//		cout << "delete[]:" << arr << endl;
//		delete[] arr;
//
//		throw; // 捕获什么抛出什么
//	}
//}
//
//int main()
//{
//	try
//	{
//		func();
//	}
//	catch (const char* s)
//	{
//		cout << s << endl;
//	}
//
//	return 0;
//}


// C++11新增noexcept，表示不会抛出异常，此时抛出异常不会被捕获
double Division(double len, double time) noexcept
{
	if (time == 0)
	{
		throw "除0错误";
	}

	return len / time;
}

void func()
{
	double len, time;
	cin >> len >> time;
	cout << Division(len, time);
}

int main()
{
	try
	{
		func();
	}
	catch (const char* s)
	{
		cout << s << endl;
	}

	return 0;
}