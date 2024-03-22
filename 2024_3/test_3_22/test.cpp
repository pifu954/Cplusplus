#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
using namespace std;


//void Func(const string& s)
//{
//	// 便利和读容器的数据--不能写
//	string::const_iterator it = s.begin();
//	while (it != s.end())
//	{
//		cout << *it << " ";
//		++it;
//	}
//	cout << endl;
//
//	//string::const_reverse_iterator rit = s.rbegin();
//	auto rit = s.rbegin();
//	while (rit != s.rend())
//	{
//		cout << *rit << " ";
//		++rit;
//	}
//	cout << endl;
//}
//
//int main()
//{
//	// 遍历和读写容器的数据
//	string s1("hello world");
//	string::iterator it = s1.begin();
//	while (it != s1.end())
//	{
//		//*it += 1;
//		cout << *it << " ";
//		++it;
//	}
//	cout << endl;
//
//	string s2("hello world");
//	string::reverse_iterator rit = s2.rbegin();
//	while (rit != s2.rend())
//	{
//
//		cout << *rit << " ";
//		++rit;
//	}
//	cout << endl;
//
//	Func(s1);
//
//	try
//	{
//		//s1[100]; // 断言，直接报错
//		s1.at(100); // 抛出异常
//	}
//	catch (const exception& e)
//	{
//		cout << e.what() << endl;
//	}
//
//	return 0;
//}

//int main()
//{
//	// insert/erase 不推荐经常使用，能少用就少用
//	// 它们可能都存在要挪动数据，效率低下
//	string s1("world");
//	s1.insert(0, "hello");
//	cout << s1 << endl;
//
//	//s1.insert(5, 1, ' ');
//	//s1.insert(5, " ");
//	s1.insert(s1.begin() + 5, ' ');
//	cout << s1 << endl;
//
//	string s2("hello world");
//	//s2.erase(5, 1);
//	//s2.erase(s2.begin() + 5);
//	//s2.erase(5, 30);
//	s2.erase(5);
//	cout << s2 << endl;
//
//	return 0;
//}

//int main()
//{
//	/*string s1("hello world");
//	s1.replace(5, 1, "%$%");
//	cout << s1 << endl;*/
//
//	// 提前开空间，避免replace时扩容
//	/*string s1 = "hello world i love you";
//	size_t num = 0;
//	size_t pos = s1.find(' ');
//	for (auto e : s1)
//	{
//		if (s1[pos] == ' ')
//		{
//			++num;
//		}
//	}
//	s1.reserve(s1.size() + 2 * num);*/
//	
//	/*while (pos != string::npos)
//	{
//		s1.replace(pos, 1, "^v^");
//		pos = s1.find(' ', pos + 3);
//	}
//	cout << s1 << endl;*/
//
//	string s1 = "hello world i love you";
//	size_t num = 0;
//	size_t pos = s1.find(' ');
//	for (auto e : s1)
//	{
//		if (s1[pos] == ' ')
//		{
//			++num;
//		}
//	}
//	string tmpstr;
//	tmpstr.reserve(s1.size() + 2 * num);
//	for (auto e : s1)
//	{
//		if (e != ' ')
//		{
//			tmpstr += e;
//		}
//		else
//		{
//			tmpstr += "^v^";
//		}
//	}
//	s1 = tmpstr;
//	cout << s1 << endl;
//
//	string s2("xxxxx");
//	s1.swap(s2); // 效率更高效
//	cout << "s1: " << s1 << endl;
//	cout << "s2: " << s2 << endl;
//
//	swap(s1, s2);
//	cout << "s1: " << s1 << endl;
//	cout << "s2: " << s2 << endl;
//
//	return 0;
//}

//int main()
//{
//	string s1("hello world");
//	cout << s1 << endl;
//	cout << s1.c_str() << endl;
//	cout << (void*)s1.c_str() << endl;
//
//	s1 += '\0';
//	s1 += '\0';
//	s1 += "*****";
//	cout << s1 << endl;
//	cout << s1.c_str() << endl; // 转换为C语言字符串的方式
//
//	string file = "test1.cpp";
//	FILE* fout = fopen(file.c_str(), "r");
//	if (fout == nullptr)
//		perror("fopen fail");
//
//	char ch = fgetc(fout);
//	while (ch != EOF)
//	{
//		cout << ch;
//		ch = fgetc(fout);
//	}
//	cout << endl;
//
//	return 0;
//}

//int main()
//{
//	string s1 = "string.cpp";
//	size_t pos = s1.find('.');
//	if (pos != string::npos)
//	{
//		//string suffix = s1.substr(pos, s1.size() - pos);
//		string suffix = s1.substr(pos);
//		cout << suffix << endl;
//	}
//
//	string s2 = "string.cpp.rar.zip";
//	size_t rpos = s2.rfind('.');
//	if (rpos != string::npos)
//	{
//		string rsuffix = s2.substr(rpos);
//		cout << rsuffix << endl;
//	}
//
//	string url = "https://legacy.cplusplus.com/reference/string/string/size/";
//	cout << url << endl;
//	size_t start = url.find("://");
//	if (start == string::npos)
//	{
//		cout << "invalid url" << endl;
//		return 0;
//	}
//	start += 3;
//	size_t finish = url.find('/', start);
//	string address = url.substr(start, finish - start);
//	cout << address << endl;
//
//	return 0;
//}

//int main()
//{
//	/*string str("Please, replace the vowels in this sentence by asterisks.");
//	size_t found = str.find_first_of("abcd");
//	while (found != string::npos)
//	{
//		str[found] = '*';
//		found = str.find_first_of("abcd", found + 1);
//	}
//	cout << str << endl;*/
//
//	string str("Please, replace the vowels in this sentence by asterisks.");
//	size_t found = str.find_first_not_of("abcd");
//	while (found != string::npos)
//	{
//		str[found] = '*';
//		found = str.find_first_not_of("abcd", found + 1);
//	}
//	cout << str << endl;
//
//	return 0;
//}

void SplitFilename(const string& str)
{
	cout << "Splitting: " << str << endl;
	size_t found = str.find_last_of("/\\");
	cout << " path: " << str.substr(0, found) << endl;
	cout << " file: " << str.substr(found + 1) << endl;
}

int main()
{
	string str1("/usr/bin/man");
	string str2("c:\\windows\\winhelp.exe");

	SplitFilename(str1);
	SplitFilename(str2);

	return 0;
}