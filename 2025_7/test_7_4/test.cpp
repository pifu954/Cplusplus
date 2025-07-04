#include <iostream>
#include <vector>
using namespace std;

class Solution
{
public:
    // 169. 多数元素
    int majorityElement(vector<int>& nums)
    {
        int ans = 0, count = 0;
        for (auto num : nums)
        {
            if (num == ans)
            {
                ++count;
            }
            else if (--count < 0)
            {
                ans = num;
                count = 1;
            }
        }
        return ans;
    }

    // 238. 除自身以外数组的乘积
    vector<int> productExceptSelf(vector<int>& nums)
    {
        int n = nums.size();
        vector<int> ans(n);
        vector<int> f(n, 1), g(n, 1);
        for (int i = 1; i < n; i++)
        {
            f[i] = f[i - 1] * nums[i - 1];
        }
        for (int i = n - 2; i >= 0; i--)
        {
            g[i] = g[i + 1] * nums[i + 1];
        }
        for (int i = 0; i < n; i++)
        {
            ans[i] = f[i] * g[i];
        }
        return ans;
    }
};

int main()
{
    vector<int> v{ 2,2,1,1,1,2,2 };
    cout << Solution().majorityElement(v) << endl;

    return 0;
}