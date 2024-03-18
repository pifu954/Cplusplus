#pragma once
#include <iostream>
#include <assert.h>
using namespace std;

class Date
{
	// 友元函数
	friend ostream& operator<<(ostream& out, const Date& d);
	friend istream& operator>>(istream& in, Date& d);

// 将const修饰的成员函数称为const成员函数，const修饰类成员函数
// 实际修饰该成员的this指针，表明在该成员函数中不能对类的任何成员进行修改
public:
	Date(int year=1, int month=1, int day=1);
	void Print() const;
	int GetMonthDay(int year, int month) const;

	Date& operator=(const Date& d);
	bool operator==(const Date& d) const;
	bool operator!=(const Date& d) const;
	bool operator<(const Date& d) const;
	bool operator<=(const Date& d) const;
	bool operator>(const Date& d) const;
	bool operator>=(const Date& d) const;

	Date operator+(int day) const;
	Date& operator+=(int day);
	Date operator-(int day) const;
	Date& operator-=(int day);

	Date& operator++();
	Date operator++(int);
	Date& operator--();
	Date operator--(int);

	int operator-(const Date& d) const;

private:
	int _year;
	int _month;
	int _day;
};

ostream& operator<<(ostream& out, const Date& d);
istream& operator>>(istream& in, Date& d);