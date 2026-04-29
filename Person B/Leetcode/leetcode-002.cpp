/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode* head = new ListNode(0);
        Addition(l1, l2, head, false);
        return head;
    }
    bool HasNext(ListNode* ptr) {
        return (ptr == nullptr) ? false : (ptr->next != nullptr);
    }
    ListNode* SafeGetNext(ListNode* ptr) {
        return (ptr == nullptr) ? nullptr : ptr->next;
    }

    // implicitly expects an initialised curr
    void Addition(ListNode* lhs, ListNode* rhs, ListNode* curr, bool carry) {
        int sum = 
            (lhs != nullptr ? lhs->val : 0) + 
            (rhs != nullptr ? rhs->val : 0) + 
            (carry ? 1 : 0);
        
        bool c = (sum >= 10);
        curr->val = sum % 10;

        if (!c && !HasNext(lhs) && !HasNext(rhs)) 
            return; // no carry, no next nodes.
        
        curr->next = new ListNode(0);
        Addition(SafeGetNext(lhs), SafeGetNext(rhs), curr->next, c);
        return;
    }
};