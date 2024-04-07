#include <iostream>
#include <string>
using namespace std;


// 基类/父类
//class Person
//{
//public:
//	void Print()
//	{
//		cout << "name:" << _name << endl;
//		cout << "age:" << _age << endl;
//	}
//
//protected:	   // 在子类可见(子类继承可访问，类外不能访问)
////private:     // 在子类不可见(子类继承不可访问，类外不能访问)
//	string _name = "张三";
//	int _age = 18;
//};
//
//// 派生类/子类
//class Student : public Person
//{
//public:
//	void func()
//	{
//		cout << _name << endl;
//		cout << "func()" << endl;
//	}
//
//protected:
//	int _stuid;
//};
//
//class Teacher : public Person
//{
//protected:
//	int _jobid;
//};
//
//int main()
//{
//	Student s;
//	s.Print();
//	s.func();
//
//	return 0;
//}


//class Person
//{
//protected:
//	string _name = "张三";
//	int _age = 18;
//};
//
//class Student : public Person
//{
//public:
//	void Print()
//	{
//		cout << "name:" << _name << endl;
//		cout << "age:" << _age << endl;
//	}
//protected:
//	// 子类和父类有同名成员，子类成员将屏蔽父类对成员的直接访问，这种情况叫隐藏，也叫重定义
//	int _age = 20;
//};
//
//int main()
//{
//	Student s;
//	s.Print();
//
//	return 0;
//}


class Person
{
public:
	Person(const string name = "light")
		:_name(name)
	{
		cout << "Person()" << endl;
	}

	Person(const Person& p)
		:_name(p._name)
	{
		cout << "Person(const Person& p)" << endl;
	}

	Person& operator=(const Person& p)
	{
		cout << "Person& operator=(const Person& p)" << endl;
		if (this != &p)
		{
			_name = p._name;
		}
		return *this;
	}

	~Person()
	{
		cout << "~Person()" << endl;
	}

protected:
	string _name;
};

class Student : public Person
{
public:
	Student(const string name, int id)
		:Person(name)
		,_id(id)
	{
		cout << "Student()" << endl;
	}

	Student(const Student& s)
		:Person(s._name)
		,_id(s._id)
	{
		cout << "Student(const Student& s)" << endl;
	}

	Student& operator=(const Student& s)
	{
		cout << "Student& operator=(const Student& s)" << endl;
		if (this != &s)
		{
			Person::_name = s._name;
			_id = s._id;
		}
		return *this;
	}

	// 由于多态的一些原因，析构函数会被处理成destructor
	~Student()
	{
		cout << "~Student()" << endl;
	}
	// 子类析构调用完成时，会自动调用父类析构，保证先析构子类，再析构父类

protected:
	int _id;
};

int main()
{
	Student s1("张三", 18);
	Student s2(s1);

	s2 = s1;

	return 0;
}