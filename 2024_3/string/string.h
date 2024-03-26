#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <assert.h>
using namespace std;


namespace ykh
{
	class string
	{
	public:
		friend ostream& operator<<(ostream& out, const string& str);
		friend istream& operator>>(istream& in, const string& str);

		typedef char* iterator;
		typedef const char* const_iterator;

		string(const char* str = "");
		string(const string& s);
		string& operator=(const string& str);
		~string();

		// iterator
		iterator begin();
		iterator end();
		const_iterator begin() const;
		const_iterator end() const;

		// relational operators
		// 不修改成员变量数据的函数，最好都加上const
		bool operator>(const string& str) const;
		bool operator>=(const string& str) const;
		bool operator==(const string& str) const;
		bool operator!=(const string& str) const;
		bool operator<(const string& str) const;
		bool operator<=(const string& str) const;

		// access
		char& operator[](size_t pos);
		const char& operator[](size_t pos) const;

		// modify
		void push_back(char ch);
		void append(const char* str);
		string& operator+=(const char ch);
		string& operator+=(const char* str);
		void clear();
		void swap(string& str);
		const char* c_str();

		// capacity
		size_t size() const;
		size_t capacity()const;
		bool empty()const;
		void reserve(size_t n);
		void resize(size_t n, char ch = '\0');

		string& insert(size_t pos, char ch);
		string& insert(size_t pos, const char* str);
		string& erase(size_t pos, size_t len = ykh::string::npos);
		size_t find(char ch, size_t pos = 0) const;
		size_t find(const char* str, size_t pos = 0) const;

	private:
		char* _str;
		size_t _size;
		size_t _capacity;

		//static size_t npos;
		// 只针对整型
		static const size_t npos = -1;

		// 错误
		// static const double dpos = 1.1;
	};

	ostream& operator<<(ostream& out, const string& str);
	istream& operator>>(istream& in, string& str);
}
