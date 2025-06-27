#include <iostream>
using namespace std;



struct TreeNode 
{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

class Solution 
{
public:
    // 226. ·­×ª¶þ²æÊ÷
    TreeNode* _invertTree(TreeNode* root)
    {
        if (root == nullptr)
        {
            return nullptr;
        }

        swap(root->left, root->right);
        _invertTree(root->left);
        _invertTree(root->right);

        return root;
    }

    TreeNode* invertTree(TreeNode* root)
    {
        return _invertTree(root);
    }
};

int main()
{


    return 0;
}