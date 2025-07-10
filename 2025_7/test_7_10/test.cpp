#include <iostream>
using namespace std;


struct ListNode 
{
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(NULL) {}
};

class Solution
{
public:
    // 142. »·ĞÎÁ´±í II
    ListNode* detectCycle(ListNode* head)
    {
        ListNode* slow = head, * fast = head;
        while (fast)
        {
            slow = slow->next;
            if (fast->next)
                fast = fast->next->next;
            else
                return nullptr;
            if (slow == fast)
                break;
        }
        if (slow != fast)
            return nullptr;

        fast = head;
        while (slow != fast)
        {
            slow = slow->next;
            fast = fast->next;
        }
        return fast;
    }
};

int main()
{

    return 0;
}