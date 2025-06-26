#include <iostream>
#include <vector>
#include <stack>
using namespace std;


class Solution
{
public:
    // 739. 每日温度
    // 利用"单调栈"可以高效解决"下一个最大/最小元素"的问题
    vector<int> dailyTemperatures(vector<int>& temperatures)
    {
        int n = temperatures.size();
        vector<int> ans(n, 0);
        stack<int> st;

        st.push(0);
        for (int i = 1; i <= n - 1; i++)
        {
            int top = st.top();
            while (!st.empty() && temperatures[i] > temperatures[top])
            {
                st.pop();  
                ans[top] = i - top;
                if (!st.empty())
                    top = st.top();
            }
            st.push(i);
        }

        return ans;
    }
};

int main()
{
    //vector<int> v = { 73,74,75,71,69,72,76,73 };
    //Solution().dailyTemperatures(v);

    vector<int> nums1{ 2,1,3 }, nums2{ 2,1,3 };
    Solution().nextGreaterElement(nums1, nums2);

    return 0;
}