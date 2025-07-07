#include <iostream>
#include <vector>
using namespace std;


class Solution
{
    using LL = long long;
public:
    // 152. 乘积最大子数组
    int maxProduct(vector<int>& nums)
    {
        int n = nums.size();
        vector<LL> f(n + 1), g(n + 1);
        f[0] = g[0] = 1;
        LL ans = INT_MIN;

        for (int i = 1; i <= n; i++)
        {
            LL x = nums[i - 1];
            LL y = f[i - 1] * nums[i - 1];
            LL z = g[i - 1] * nums[i - 1];
            f[i] = max(x, max(y, z));
            g[i] = min(x, min(y, z));
            ans = max(ans, f[i]);
        }
        return static_cast<int>(ans);
    }
};

int main()
{

    return 0;
}