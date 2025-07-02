#include <iostream>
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
    // 206. ·´×ªÁ´±í
    ListNode* reverseList(ListNode* head)
    {
        if (head == nullptr || head->next == nullptr)
            return head;

        ListNode* rhead = reverseList(head->next);
        head->next->next = head;
        head->next = nullptr;

        return rhead;
    }
};

int main()
{

    return 0;
}