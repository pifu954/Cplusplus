#include <iostream>
#include <list>
using namespace std;

// 160. Ïà½»Á´±í
struct ListNode 
{
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(NULL) {}
};
 
class Solution
{
public:
    ListNode* getIntersectionNode(ListNode* headA, ListNode* headB)
    {
        if (headA == nullptr || headB == nullptr)
            return nullptr;

        ListNode* pA = headA, * pB = headB;
        while (pA != pB)
        {
            pA = pA == nullptr ? headB : pA->next;
            pB = pB == nullptr ? headA : pB->next;
        }

        if (pA == nullptr)
            return nullptr;

        return pA;
    }
};

