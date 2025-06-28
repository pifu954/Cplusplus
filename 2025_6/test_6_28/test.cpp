#include <iostream>
#include <vector>
using namespace std;

class Solution
{
public:
	// 221. 最大正方形
	int maximalSquare(vector<vector<char>>& matrix)
	{
		if (matrix.empty() || matrix[0].empty())
			return 0;

		// int ans = 0;
		// int rows = matrix.size(), cols = matrix[0].size();
		// vector<vector<int>> dp(rows, vector<int>(cols, 0));
		// for(int i = 0; i < rows; i++)
		// {
		// 	for(int j = 0; j < cols; j++)
		// 	{
		// 		if(matrix[i][j] == '1')
		// 		{
		// 			if(i == 0 || j == 0)
		// 			{
		// 				dp[i][j] = 1;
		// 			}
		// 			else
		// 			{
		// 				dp[i][j] = min({dp[i-1][j], dp[i][j-1], dp[i-1][j-1]}) + 1;
		// 			}
		// 			ans = max(ans, dp[i][j]);
		// 		}
		// 	}
		// }
		// return ans * ans;

		// 滚动数组优化
		int ans = 0, prev = 0;
		int rows = matrix.size(), cols = matrix[0].size();
		vector<int> dp(cols + 1, 0);
		for (int i = 1; i <= rows; i++)
		{
			for (int j = 1; j <= cols; j++)
			{
				int tmp = dp[j];
				if (matrix[i - 1][j - 1] == '1')
				{
					dp[j] = min({ dp[j], dp[j - 1], prev }) + 1;
					ans = max(ans, dp[j]);
				}
				else
				{
					dp[j] = 0;
				}
				prev = tmp;
			}
			prev = 0;
		}
		return ans * ans;
	}
};

int main()
{

	return 0;
}