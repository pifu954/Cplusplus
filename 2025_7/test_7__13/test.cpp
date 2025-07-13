#include <iostream>
#include <vector>
#include <unordered_set>
using namespace std;

class Solution
{
public:
    // 139. µ¥´Ê²ð·Ö
    bool wordBreak(string s, vector<string>& wordDict)
    {
        unordered_set<string> hash;
        for (auto& word : wordDict)
            hash.insert(word);

        int n = s.size();
        vector<bool> dp(n + 1);
        dp[0] = true;
        s = ' ' + s;
        for (int i = 1; i <= n; i++)
            for (int j = i; j > 0; j--)
            {
                if (dp[j - 1] && hash.count(s.substr(j, i - j + 1)))
                {
                    dp[i] = true;
                    break;
                }
            }
        return dp[n];
    }
};

int main()
{

    return 0;
}