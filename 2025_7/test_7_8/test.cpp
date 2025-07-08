#include <iostream>
#include <vector>
using namespace std;


struct ListNode 
{
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

class Solution
{
public:
    // 148. ÅÅÐòÁ´±í
    ListNode* sortList(ListNode* head)
    {
        if (!head || !head->next)
            return head;

        ListNode* slow = head, * fast = head->next;
        while (fast && fast->next)
        {
            slow = slow->next;
            fast = fast->next->next;
        }
        ListNode* second = slow->next;
        slow->next = nullptr;
        ListNode* first = head;

        first = sortList(first);
        second = sortList(second);
        return mergeList(first, second);
    }

    ListNode* mergeList(ListNode* left, ListNode* right)
    {
        ListNode* dummy = new ListNode(0);
        ListNode* tail = dummy;
        while (left && right)
        {
            if (left->val < right->val)
            {
                tail->next = left;
                left = left->next;
            }
            else
            {
                tail->next = right;
                right = right->next;
            }
            tail = tail->next;
        }
        if (left)
        {
            tail->next = left;
        }
        else
        {
            tail->next = right;
        }
        return dummy->next;
    }
};

int main()
{
    ListNode* head = new ListNode(4);
    ListNode* tmp = head;
    tmp->next = new ListNode(2);
    tmp = tmp->next;
    tmp->next = new ListNode(1);
    tmp = tmp->next;
    tmp->next = new ListNode(3);
    Solution().sortList(head);

    return 0;
}