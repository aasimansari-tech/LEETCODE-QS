class Solution {
public:
    ListNode* partition(ListNode* head, int x) {
        ListNode lessDummy(0);
        ListNode geDummy(0);
        ListNode* lessTail = &lessDummy;
        ListNode* geTail = &geDummy;
        while (head != nullptr) {
            if (head->val < x) {
                lessTail->next = head;
                lessTail = head;
            } else {
                geTail->next = head;
                geTail = head;
            }
            head = head->next;
        }
        geTail->next = nullptr;
        lessTail->next = geDummy.next;
        return lessDummy.next;
    }
};
