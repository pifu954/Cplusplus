#include <iostream>
#include <vector>
#include <stack>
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

// 155. 最小栈
class MinStack {
public:
    MinStack() {

    }

    void push(int val) {
        st.push(val);
        if (v.empty())
            v.push_back(val);
        else if (!v.empty() && v.back() >= val)
            v.push_back(val);
    }

    void pop() {
        if (st.top() == v.back())
        {
            v.pop_back();
        }
        st.pop();
    }

    int top() {
        return st.top();
    }

    int getMin() {
        return v.back();
    }

    stack<int> st;
    vector<int> v;
};

int main()
{

    return 0;
}