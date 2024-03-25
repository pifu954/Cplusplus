#include <iostream>
#include <string>
using namespace std;


// HJ1 字符串最后一个单词的长度
//int main()
//{
//    int num = 0, i = 0;
//    string str;
//    getline(cin, str);
//    i = str.rfind(' ');
//    ++i;
//    while (str[i] != '\0')
//    {
//        ++num;
//        ++i;
//    }
//    cout << num << endl;
//}


// 387. 字符串中的第一个唯一字符
//int main()
//{
//    size_t i = 0;
//    string str;
//    cin >> str;
//    char count[26] = { 0 };
//    while (str[i] != '\0')
//    {
//        count[str[i] - 'a']++;
//        ++i;
//    }
//    i = 0;
//    while (str[i] != '\0')
//    {
//        if (count[str[i] - 'a'] == 1)
//        {
//            cout << str.find(str[i]) << endl;
//            return 0;
//        }
//        ++i;
//    }
//    cout << -1 << endl;
//    return 0;
//}

//int main()
//{
//    for (size_t i = 0; i < s.size(); ++i)
//    {
//        if (s.find(s[i]) == s.rfind(s[i]))
//        {
//            return s.find(s[i]);
//        }
//    }
//    return -1;
//}


// 415. 字符串相加
//int main()
//{
//    string num1("456"), num2("77");
//    int end1 = num1.size() - 1, end2 = num2.size() - 1;
//    int next = 0;
//    string strRet;
//    strRet.reserve(num1.size() > num2.size() ? num1.size() + 1 : num2.size() + 1);
//    while (end1 >= 0 || end2 >= 0)
//    {
//        int val1 = end1 >= 0 ? num1[end1] - '0' : 0;
//        int val2 = end2 >= 0 ? num2[end2] - '0' : 0;
//        int ret = val1 + val2 + next;
//        next = ret / 10;
//        ret %= 10;
//        strRet += (ret + '0');
//
//        --end1;
//        --end2;
//    }
//
//    if (next == 1)
//    {
//        strRet += '1';
//    }
//    reverse(strRet.begin(), strRet.end());
//    return 0;
//}


// LCR 192. 把字符串转换成整数(atoi)
int main()
{
    string str("42");
    int ret = 0, bndry = INT_MAX/10;
    int i = 0, flag = 1, length = str.size();
    if (length == 0)
        return 0;
    while (str[i] == ' ')
    {
        if (++i == length)
            return 0;
    }
    if (str[i] == '-')
        flag = -1;
    if (str[i] == '-' || str[i] == '+')
        ++i;
    for (int j = i; j < length; ++j)
    {
        if (str[j] < '0' || str[j] > '9')
            break;
        if (ret > bndry || ret == bndry && str[j] > '7')
            return flag == 1 ? INT_MAX : INT_MIN;
        ret = ret * 10 + (str[j] - '0');
    }
    return ret * flag;
}
