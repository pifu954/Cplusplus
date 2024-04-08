#include <iostream>
#include <queue>
#include <vector>
using namespace std;


//class Person
//{
//public:
//	string _name; // 姓名
//};
//
//class Student : public Person
//{
//protected:
//	int _num; // 学号
//};
//
//class Teacher : public Person
//{
//protected:
//	int _id; // 职工编号
//};
//
//class Assistant : public Student, public Teacher
//{
//protected:
//	string _majorCourse; // 主修课程
//};
//
//void Test()
//{
//	Assistant a;
//	// 具有二义性无法明确知道访问的是哪一个
//	a._name = "peter";
//
//	// 显式指定访问父类成员可以解决二义性问题，但是无法解决数据冗余
//	a.Student::_name = "xxx";
//	a.Teacher::_name = "yyy";
//}
//
//int main()
//{
//	Test();
//
//	return 0;
//}

// 使用虚继承解决二义性与数据冗余的问题，但是会降低效率
//class A
//{
//public:
//	int _a;
//};
//
//class B : virtual public A
//{
//public:
//	int _b;
//}; 
//
//class C : virtual public A
//{
//public:
//	int _c;
//};
//
//class D : public B, public C
//{
//public:
//	int _d;
//};
//
//int main()
//{
//	D d;
//	d.B::_a = 1;
//	d.C::_a = 2;
//	d._b = 3;
//	d._c = 4;
//	d._d = 5;
//
//	return 0;
//}

// 公有继承 -- is-a
//class A
//{
//public:
//	void func()
//	{}
//
//protected:
//	int _a1;
//	int _a2;
//};
//// A改动可能会影响B
//class B : public A
//{};
//// B可以直接使用A的3个成员
//// 耦合度高
//
//// 组合 -- has-a
//class C
//{
//public:
//	void func()
//	{}
//
//protected:
//	int _c1;
//	int _c2;
//};
//// C改动保护和私有成员基本上不影响D
//class D
//{
//private:
//	C _cc;
//};
//// D可以直接使用C的1个成员，间接使用另外2个成员
//// 耦合度低


// 多态
// 1、虚函数的重写
// 2、父类的指针或引用去调用
//class Person
//{
//public:
//  // 虚函数
//	virtual void BuyTicket()
//	{
//		cout << "买票 --> 全价" << endl;
//	}
//};
//
//class Student : public Person
//{
//public:
//	// 重写/覆盖
//	virtual void BuyTicket()
//	{
//		cout << "买票 --> 半价" << endl;
//	}
//};
//
//void func(Person p)
//{
//	p.BuyTicket();
//}
//
//int main()
//{
//	Person pt;
//	Student st;
//
//	/*pt.BuyTicket();
//	st.BuyTicket();*/
//	func(pt);
//	func(st);
//
//	return 0;
//}


//class Person
//{
//public:
//	virtual ~Person()
//	{
//		cout << "~Person()" << endl;
//	}
//};
//
//class Student : public Person
//{
//public:
//	virtual ~Student()
//	{
//		cout << "~Student()" << endl;
//	}
//};
//
//int main()
//{
//	Person* ptr1 = new Person;
//	Person* ptr2 = new Student;
//
//	delete ptr1;
//	delete ptr2;
//
//	return 0;
//}


/////////////////////////////////////////////////////////////////////

class Solution {
public:
    // 215. 数组中的第K个最大元素
    int findKthLargest(vector<int>& nums, int k) {
        priority_queue<int, vector<int>, greater<int>> q;
        vector<int>::iterator it = nums.begin();
        while (it != nums.end())
        {
            q.push(*it);
            ++it;
        }
        while (nums.size() - k)
        {
            q.pop();
            ++k;
        }
        return q.top();
    }
};

int main()
{
    vector<int> v;
    v.push_back(3);
    v.push_back(2);
    v.push_back(1);
    v.push_back(5);
    v.push_back(6);
    v.push_back(4);

    int result = Solution().findKthLargest(v, 2);
    cout << result << endl;

    return 0;
}