#include <iostream>
#include <vector>
using namespace std;

class Solution
{
public:
    // 198. ¥Úº“ΩŸ…·
    int rob(vector<int>& nums)
    {
        if (nums.empty())
            return 0;

        int n = nums.size();
        if (1 == n)
            return nums[0];

        vector<int> dp(n);
        dp[0] = nums[0];
        dp[1] = max(nums[0], nums[1]);

        for (int i = 2; i < n; i++)
        {
            dp[i] = max(dp[i - 2] + nums[i], dp[i - 1]);
        }

        return dp[n - 1];
    }
};

int main()
{

    return 0;
}