#include <iostream>
#include <vector>
#include <stack>
#include <string>
using namespace std;


// 多态的条件
// 1、虚函数的重写 -- 三同(函数名、参数、返回值)
// 2、父类的指针或引用调用
// 接口继承 -- 重写继承父类这个函数的实现
//class Person
//{
//public:
//	virtual void BuyTicket() { cout << "买票 -> 全价" << endl; }
//};
//
//class Student : public Person
//{
//	//virtual void BuyTicket() { cout << "买票 -> 半价" << endl; }
//	void BuyTicket() { cout << "买票 -> 半价" << endl; }
//	// virtual关键字可以省略，因为它继承父类的接口，重写实现
//};
//
//void func(Person* p)
//{
//	// 不满足多态 -- 看调用者的类型，调用这个类型的成员函数
//	// 满足多态   -- 看指向的对象的类型，调用指向的对象的成员函数
//	p->BuyTicket();
//}
//
//int main()
//{
//	Person pt;
//	Student st;
//
//	func(&pt);
//	func(&st);
//
//	return 0;
//}


//多态的条件
// 1、虚函数的重写 -- 三同(函数名、参数、返回值)
//		-- 例外(协变)：返回值可以不同，必须是父子关系指针或引用
//		-- 例外：子类虚函数可以不加virtual
// 2、父类的指针或引用调用
//class Person
//{
//public:
//	virtual Person* BuyTicket() 
//	{ 
//		cout << "买票 -> 全价" << endl; 
//		return nullptr;
//	}
//};
//
//class Student : public Person
//{
//	Student* BuyTicket()
//	{
//		cout << "买票 -> 半价" << endl;
//		return nullptr;
//	}
//};
//
//void func(Person& p)
//{
//	p.BuyTicket();
//}
//
//int main()
//{
//	Person pt;
//	Student st;
//
//	func(pt);
//	func(st);
//
//	return 0;
//}


// final：修饰虚函数，表示虚函数不能再被重写
//class Game
//{
//	virtual void evaluate() final {}
//};
//
//class Pokemon : public Game
//{
//	virtual void evaluate() { cout << "Quality game!" << endl; }
//};
//
//int main()
//{
//	return 0;
//}

// override：检查派生类虚函数是否重写了基类某个虚函数，如果没有重写编译器报错
//class Game
//{
//	virtual void evaluate() {}
//};
//
//class Pokemon : public Game
//{
//	virtual void evaluate() override {}
//};
//
//int main()
//{
//	return 0;
//}


// 抽象类
// 在虚函数后面加上 =0，则这个函数为纯虚函数。
// 包含纯虚函数的类叫做抽象类（也叫接口类），抽象类不能实例化出对象。
// 派生类继承后也不能实例化出对象，只有重写纯虚函数，派生类才能实例化出对象。
// 纯虚函数规范了派生类必须重写，另外纯虚函数更体现了接口继承。
//class Game
//{
//	// 纯虚函数 -- 抽象类 -- 不能实例化出对象
//	virtual void evaluate() = 0;
//};
//
//// 一个类型在现实中没有对应的实体，我们就可以定义一个类为抽象类
//
//class Pokemon : public Game
//{
//	virtual void evaluate() { cout << "Quality game!" << endl; }
//};
//
//int main()
//{
//	//Game game;
//	Pokemon game;
//
//	return 0;
//}


//class Base
//{
//public:
//	virtual void func1()
//	{
//		cout << "func1()" << endl;
//	}
//
//private:
//	int _a;
//	char _ch;
//};
//
//int main()
//{
//	Base y;
//	cout << sizeof(y) << endl;
//	// 得到结果为16字节，函数中虚函数会生成一个虚函数表指针(虚表指针)
//	// 虚函数表指针指向一个虚函数表(虚表)，虚函数表本质是一个虚函数指针数组
//
//	return 0;
//}


///////////////////////////////////////////////////////////////////////////////
class Solution {
public:
    // 150. 逆波兰表达式求值
    int evalRPN(vector<string>& tokens) {
        stack<int> st;
        for (auto& str : tokens)
        {
            if (str == "+" || str == "-" || str == "*" || str == "/")
            {
                int right = st.top();
                st.pop();
                int left = st.top();
                st.pop();
                switch (str[0])
                {
                case '+':
                    st.push(left + right);
                    break;
                case '-':
                    st.push(left - right);
                    break;
                case '*':
                    st.push(left * right);
                    break;
                case '/':
                    st.push(left / right);
                    break;
                }
            }
            else
            {
                st.push(stoi(str));
            }
        }
        return st.top();
    }

    // JZ31 栈的压入、弹出序列
    bool IsPopOrder(vector<int>& pushV, vector<int>& popV) {
        stack<int> st;

        int pushi = 0, popi = 0;
        while (pushi < pushV.size())
        {
            st.push(pushV[pushi++]);

            while (!st.empty() && st.top() == popV[popi])
            {
                st.pop();
                ++popi;
            }
        }
        return st.empty();
    }
};

int main()
{
    return 0;
}