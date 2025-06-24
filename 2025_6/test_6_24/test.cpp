#include <iostream>
using namespace std;


// 236. 二叉树的最近公共祖先
struct TreeNode 
{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};
 
class Solution 
{
public:
    TreeNode* ret;

    /*公共父节点满足以下公式：
    (lson && rson) || ((root == p || root == q) && (lson || rson))
    1、左右子树存在两个节点时，当前节点就是公共父节点
    2、当前节点为p或q节点时，当前节点子树包含另一查找节点，当前节点为公共父节点
    使用递归的方式由底部向上查找，可以保证找到的节点是最深的
    */
    bool dfs(TreeNode* root, TreeNode* p, TreeNode* q)
    {
        if (root == nullptr)
            return false;

        bool lson = dfs(root->left, p, q);
        bool rson = dfs(root->right, p, q);

        if ((lson && rson) || ((root == p || root == q) && (lson || rson)))
            ret = root;

        return lson || rson || (root->val == p->val) || (root->val == q->val);
    }

    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q)
    {
        dfs(root, p, q);
        return ret;
    }
};