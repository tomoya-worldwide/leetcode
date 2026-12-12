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
// Dummy + Two Pointer
class Solution {
public:
    ListNode* deleteDuplicates(ListNode* head) {
        ListNode dummy(0, head);
        ListNode* prev = &dummy;
        ListNode* node = head;

        while (node && node->next) {
            if (node->val == node->next->val) {
                while (node->next && node->val == node->next->val) {
                    node = node->next;
                }
                node = node->next;
                prev->next = node;
            } else {
                prev = node;
                node = node->next;
            }
        }

        return dummy.next;
    }
};

// グループ境界を利用する
class Solution {
public:
    ListNode* deleteDuplicates(ListNode* head) {
        ListNode dummy(0, head);
        ListNode* prev = &dummy;
        ListNode* node = head;

        while (node) {
            while (node->next && node->val == node->next->val) {
                node = node->next;
            }

            if (prev->next != node) {
                prev->next = node->next;
            } else {
                prev = node;
            }

            node = node->next;
        }

        return dummy.next;
    }
};

// prevを基準にする方法
class Solution {
public:
    ListNode* deleteDuplicates(ListNode* head) {
        ListNode dummy(0, head);
        ListNode* prev = &dummy;

        while (prev->next) {
            ListNode* node = prev->next;

            if (!node->next || node->val != node->next->val) {
                prev = node;
                continue;
            }

            int duplicated_val = node->val;

            while (node && node->val == duplicated_val) {
                node = node->next;
            }

            prev->next = node;
        }

        return dummy.next;
    }
};

// 再帰処理
class Solution {
public:
    ListNode* deleteDuplicates(ListNode* head) {
        if (!head || !head->next) {
            return head;
        }

        if (head->val != head->next->val) {
            head->next = deleteDuplicates(head->next);
            return head;
        }

        int duplicated_val = head->val;

        while (head && head->val == duplicated_val) {
            head = head->next;
        }

        return deleteDuplicates(head);
    }
};