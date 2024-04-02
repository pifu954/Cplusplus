#include <iostream>
#include <string>
using namespace std;


class Solution 
{
public:
    // 125. 验证回文串
    bool isPalindrome(string s)
    {
        string check;
        for (auto e : s)
        {
            // 判断当前位置是否为字符
            if (isalnum(e))
                check += tolower(e);
        }
        string rev_s(check.rbegin(), check.rend());
        return check == rev_s;
    }


    // 541. 反转字符串 II
    // 官方题解
    /*string reverseStr(string s, int k) {
        int n = s.length();
        for (int i = 0; i < n; i += 2 * k) {
            reverse(s.begin() + i, s.begin() + min(i + k, n));
        }
        return s;
    }*/

    void reverse(string& s, size_t begin, size_t end)
    {
        while (begin < end)
        {
            swap(s[begin], s[end]);
            ++begin;
            --end;
        }
    }

    string reverseStr(string s, int k)
    {
        if (s.size() == 1)
            return s;
        // 字符串长度比要翻转的k值小时，全部翻转
        if (k > s.size())
        {
            reverse(s, 0, s.size() - 1);
            return s;
        }
        for (size_t i = 0; i < s.size(); ++i)
        {
            if (i % (2 * k) == 0)
            {
                size_t j = i;
                size_t res = j + k - 1;
                // 2*k位置后字符数不足k时，全部翻转
                if (res > s.size())
                {
                    reverse(s, j, s.size() - 1);
                    return s;
                }
                while (j < res && s.size() >= k)
                {
                    swap(s[j], s[res]);
                    ++j;
                    --res;
                }
            }
        }
        return s;
    }

    // 557. 反转字符串中的单词 III
    string reverseWords(string s)
    {
        int start = 0;
        for (size_t i = 0; i < s.size(); ++i)
        {
            if (s[i] == ' ')
            {
                reverse(s, start, i - 1);
                start = i + 1;
            }
        }
        // 翻转后最后一个单词需要单独处理
        reverse(s, start, s.size() - 1);
        return s;
    }
};

int main()
{
    Solution str;
    /*string s = "race a car";
    bool flag = str.isPalindrome(s);
    printf("%d", flag);*/

    /*string s = "abcdefg";
    str.reverseStr(s, 8);*/

    string s = "Let's take LeetCode contest";
    str.reverseWords(s);

    return 0;
}

