#define _CRT_SECURE_NO_WARNINGS 1

#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;


class Date
{
	friend istream& operator>>(istream& in, Date& d);
	friend ostream& operator<<(ostream& out, const Date& d);

public:
	Date(int year=1, int month=1, int day=1)
		:_year(year)
		, _month(month)
		, _day(day)
	{}

private:
	int _year;
	int _month;
	int _day;
};

istream& operator>>(istream& in, Date& d)
{
	in >> d._year >> d._month >> d._day;
	return in;
}

ostream& operator<<(ostream& out, const Date& d)
{
	out << d._year << " " << d._month << " " << d._day;
	return out;
}

//int main()
//{
//	Date d(2024, 5, 9);
//	cout << d._year << " " << d._month << " " << d._day << endl;
//	printf("%d %d %d\n", d._year, d._month, d._day);
//
//	cout.sync_with_stdio(false);
//
//	cout << d._year << " " << d._month << " " << d._day << endl;
//	printf("%d %d %d\n", d._year, d._month, d._day);
//
//	cin.sync_with_stdio(false);
//
//	cin >> d._year >> d._month >> d._day;
//	cout << d._year << " " << d._month << " " << d._day << endl;
//
//	scanf("%d %d %d", &d._year, &d._month, &d._day);
//	cout << d._year << " " << d._month << " " << d._day << endl;
//
//	return 0;
//}


struct SeverInfo
{
	char _address[32];
	double _d;

	Date _date;
};

// 1、二进制读写
// 二进制方式写数据，容器都要小心，不能用二进制方式写容器
class BinIO
{
public:
	BinIO(const char* filename = "Bin.bin")
		:_filename(filename)
	{}

	void Write(const SeverInfo& winfo)
	{
		ofstream ofs(_filename, ios_base::out | ios_base::binary);
		ofs.write((char*)&winfo, sizeof(winfo));

		ofs.close();
	}

	void Read(SeverInfo& rinfo)
	{
		ifstream ifs(_filename, ios_base::in | ios_base::binary);
		ifs.read((char*)&rinfo, sizeof(rinfo));

		ifs.close();
	}

private:
	string _filename;
};

//int main()
//{
//	BinIO bin;
//	SeverInfo sl = { "192.168.10.1", 13.14, { 2024, 5, 9 } };
//	bin.Write(sl);
//
//	SeverInfo rl;
//	bin.Read(rl);
//	cout << rl._address << endl;
//	cout << rl._d << endl;
//	cout << rl._date << endl;
//
//	return 0;
//}

// 2、文本读写
class TextIO
{
public:
	TextIO(const char* filename = "Text.text")
		:_filename(filename)
	{}

	void Write(const SeverInfo& winfo)
	{
		ofstream ofs(_filename, ios_base::out);
		ofs << winfo._address << endl;
		ofs << winfo._d << endl;
		ofs << winfo._date << endl;

		ofs.close();
	}

	void Read(SeverInfo& rinfo)
	{
		ifstream ifs(_filename, ios_base::in);
		ifs >> rinfo._address;
		ifs >> rinfo._d;
		ifs >> rinfo._date;

		ifs.close();
	}

private:
	string _filename;
};

//int main()
//{
//	TextIO text;
//	SeverInfo wl = { "255.255.255.255", 3.14, { 2077, 7, 7 } };
//	text.Write(wl);
//
//	SeverInfo rl;
//	text.Read(rl);
//	cout << rl._address << endl;
//	cout << rl._d << endl;
//	cout << rl._date << endl;
//
//	return 0;
//}

//int main()
//{
//	char sql1[128];
//	char name[10];
//	cin >> name;
//
//	sprintf(sql1, "select * from t_score where name='%s'", name);
//	cout << sql1 << endl;
//
//	string sql2;
//	sql2 += "select * from t_score where name='";
//	sql2 += name;
//	sql2 += "'";
//	cout << sql2 << endl;
//
//	Date d(2024, 5, 9);
//	stringstream sql3;
//	sql3 << "select * from _data where name='" << d << "'";
//	cout << sql3.str() << endl;
//
//	return 0;
//}

struct ChatInfo
{
	char _address[32];
	double _d;
	Date _date;
	string _message;
};

int main()
{
	ChatInfo winfo = { "192.192.192.192", 11.11, { 2024, 5, 9 }, "逍遥叹" };
	stringstream oss;
	oss << winfo._address << endl;
	oss << winfo._d << endl;
	oss << winfo._date << endl;
	oss << winfo._message << endl;

	ChatInfo rinfo;
	stringstream iss(oss.str());
	iss >> rinfo._address;
	iss >> rinfo._d;
	iss >> rinfo._date;
	iss >> rinfo._message;

	cout << rinfo._address << endl;
	cout << rinfo._d << endl;
	cout << rinfo._date << endl;
	cout << rinfo._message << endl;

	return 0;
}