#include <iostream>
#include <string>
using namespace std;

// 类模板声明和定义分离会出现链接错误，尽量声明定义放到同一个文件
//template<class T>
//class Vector
//{
//public:
//	Vector(size_t capacity = 10)
//		:_pData(new T[capacity])
//		,_size(0)
//		,_capacity(capacity)
//	{}
//
//	~Vector();
//
//	T& operator[](size_t pos)
//	{
//		return _pData[pos];
//	}
//
//private:
//	T* _pData;
//	size_t _size;
//	size_t _capacity;
//};
//
//// 类内声明，类外定义，类外定义要指定类型
//template<class T>
//Vector<T>::~Vector()
//{
//	delete[] _pData;
//	_size = _capacity = 0;
//}
//
//int main()
//{
//	//Vector v1; //类名
//	Vector<int> v1; // 类型
//
//	return 0;
//}


// STL六大组件：仿函数、算法、迭代器、空间配置器(内存池)、容器、配接器

// string
//int main()
//{
//	string s1;
//	string s2("hello world");
//	cout << s2 << endl;
//	string s3 = "hello world";
//	string s4(s3, 6, 3);
//	cout << s4 << endl;
//	string s5(s3, 6, 13);
//	cout << s5 << endl;
//	string s6(s3, 6);
//	cout << s6 << endl;
//
//	string s7("hello world", 5);
//	cout << s7 << endl;
//
//	string s8(20, '*');
//	cout << s8 << endl;
//
//	for (size_t i = 0; i < s2.size(); ++i)
//	{
//		++s2[i];
//	}
//	cout << s2 << endl;
//
//	cout << "-------------------------------------------" << endl;
//
//	string s9 = "hello world";
//	cout << s9.size() << endl;
//	cout << s9.length() << endl; // size和length作用相同
//	cout << s9.capacity() << endl;
//	cout << s9.max_size() << endl;
//
//	return 0;
//}

//int main()
//{
//	string s1 = "hello world";
//	s1.push_back('!');
//	cout << s1 << endl;
//	s1.append(" peace");
//	cout << s1 << endl;
//
//	string s2("hello world");
//	s2 += "!";
//	cout << s2 << endl;
//	s2 += " peace";
//	cout << s2 << endl;
//
//	return 0;
//}

//int main()
//{
//	// 观察扩容情况
//	// vs中数据小于开辟出的数组大小不会扩容，而是浪费指针
//	// 当数据大于开辟出的数组时，会浪费指针，把数据存到指针指向的空间
//	// 不同的编译器扩容不同，vs是1.5倍扩容，Linux下是2倍扩容
//	string s;
//	size_t sz = s.capacity();
//	cout << "making s grow:" << endl;
//	cout << "capacity changed: " << sz << endl;
//	for (size_t i = 0; i < 100; ++i)
//	{
//		s.push_back('c');
//		if (sz != s.capacity())
//		{
//			sz = s.capacity();
//			cout << "capacity changed: " << sz << endl;
//		}
//	}
//	return 0;
//}

//int main()
//{
//	// reserve仅会扩容
//	string s1;
//	s1.reserve();
//	cout << s1.capacity() << endl;
//	s1.reserve(100);
//	cout << s1.capacity() << endl;
//	cout << s1.size() << endl;
//
//	// resize扩容的同时还会初始化，第二个参数不给默认为'\0'
//	// resize还会更改大小，缩小只会减少长度，不会缩容
//	string s2;
//	s2.resize(100, 'x');
//	cout << s2.capacity() << endl;
//	cout << s2.size() << endl;
//	s2.resize(5);
//	cout << s2.capacity() << endl;
//	cout << s2.size() << endl;
//
//	return 0;
//}

int main()
{
	string s = "hello world";
	string::iterator it = s.begin();
	while (it != s.end())
	{
		cout << *it << " ";
		++it;
	}
	cout << endl;
	return 0;
}
