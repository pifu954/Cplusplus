#include <iostream>
using namespace std;


// 234. »ØÎÄÁ´±í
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
    bool isPalindrome(ListNode* head)
    {
        if (head == nullptr)
            return false;

        ListNode* slow = head, * fast = head;
        while (fast != nullptr && fast->next != nullptr)
        {
            slow = slow->next;
            fast = fast->next->next;
        }

        ListNode* tmp = nullptr, * pHead = nullptr;
        while (slow != nullptr)
        {
            tmp = slow;
            slow = slow->next;
            tmp->next = pHead;
            pHead = tmp;
        }

        while (pHead != nullptr)
        {
            if (head->val != pHead->val)
                return false;
            head = head->next;
            pHead = pHead->next;
        }
        return true;
    }
};
int main()
{
    ListNode* n1 = new ListNode(1);
    ListNode* n2 = new ListNode(2);
    ListNode* n3 = new ListNode(2);
    ListNode* n4 = new ListNode(1);

    n1->next = n2;
    n2->next = n3;
    n3->next = n4;

    cout << Solution().isPalindrome(n1);

    return 0;
}