class Solution {
public:
    ListNode* deleteDuplicates(ListNode* head) {
        ListNode dummy(0, head);
        ListNode* prev = &dummy;
        while (prev->next != nullptr) {
            ListNode* cur = prev->next;
            if (cur->next != nullptr && cur->val == cur->next->val) {
                int dupVal = cur->val;
                while (cur != nullptr && cur->val == dupVal) {
                    cur = cur->next;
                }
                prev->next = cur;
            } else {
                prev = prev->next;
            }
        }
        return dummy.next;
    }
};
