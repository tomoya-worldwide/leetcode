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

// ベーシックな解法：Dummy Node + 反復処理
class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode dummy{};
        ListNode* node = &dummy;
        int carry = 0;

        // 両方のリストを走査し終えても繰り上がりが残る場合がある
        while (l1 || l2 || carry) {
            int sum = carry;

            // ポインタは値渡しなので、走査用の変数を別途用意する必要はない
            if (l1) {
                sum += l1->val;
                l1 = l1->next;
            }

            if (l2) {
                sum += l2->val;
                l2 = l2->next;
            }

            carry = sum / 10;

            // ローカル変数のアドレスを保存すると、寿命終了後にダングリングポインタになる
            node->next = new ListNode(sum % 10);
            node = node->next;
        }

        return dummy.next;
    }
};

// 参考：三項演算子を使った解法
class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode dummy{};
        ListNode* node = &dummy;
        int carry = 0;

        while (l1 || l2 || carry) {
            int x = l1 ? l1->val : 0;
            int y = l2 ? l2->val : 0;
            int sum = x + y + carry;

            node->next = new ListNode(sum % 10);
            node = node->next;
            carry = sum / 10;

            l1 = l1 ? l1->next : nullptr;
            l2 = l2 ? l2->next : nullptr;
        }

        return dummy.next;
    }
};

// 参考：Dummy Nodeなしの反復処理
class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode* head = nullptr;
        ListNode* node = nullptr;
        int carry = 0;

        while (l1 || l2 || carry) {
            int sum = carry;

            if (l1) {
                sum += l1->val;
                l1 = l1->next;
            }

            if (l2) {
                sum += l2->val;
                l2 = l2->next;
            }

            carry = sum / 10;
            ListNode* new_node = new ListNode(sum % 10);

            // Dummy Nodeがないため、先頭ノードを特別扱いする必要がある
            if (!head) {
                head = new_node;
            } else {
                node->next = new_node;
            }

            node = new_node;
        }

        return head;
    }
};

// 参考：再帰
class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        return add(l1, l2, 0);
    }

private:
    ListNode* add(ListNode* l1, ListNode* l2, int carry) {
        if (!l1 && !l2 && !carry) {
            return nullptr;
        }

        int sum = carry;

        if (l1) {
            sum += l1->val;
            l1 = l1->next;
        }

        if (l2) {
            sum += l2->val;
            l2 = l2->next;
        }

        ListNode* node = new ListNode(sum % 10);

        // 反復処理で保持していた状態を、次の関数呼び出しに渡す
        // 再帰呼び出し後に代入処理が残るため、末尾再帰ではない
        node->next = add(l1, l2, sum / 10);

        return node;
    }
};

// 参考：既存ノードの再利用（破壊的操作）
class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode* head = l2;
        ListNode* node = nullptr;
        int carry = 0;

        while (l2) {
            int sum = l2->val + carry;

            if (l1) {
                sum += l1->val;
                l1 = l1->next;
            }

            l2->val = sum % 10;
            carry = sum / 10;

            // l2の方が短い場合、l1の残りをコピーせずにつなぎ替える
            if (!l2->next) {
                l2->next = l1;

                // 接続したノードの二重加算を防ぐ
                l1 = nullptr;
            }

            node = l2;
            l2 = l2->next;
        }

        // 新規ノードの確保は最大1個
        if (carry) {
            node->next = new ListNode(carry);
        }

        // 入力リストが変更される。Aliasingや所有権、二重解放に注意
        return head;
    }
};

// 参考：固定幅整数への変換（制約を満たせないため不正解）
class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        // 64bitのunsigned long longでは最大100桁という制約を満たせない
        unsigned long long sum = toInteger(l1) + toInteger(l2);

        ListNode dummy{};
        ListNode* node = &dummy;

        // 合計が0の場合でもノードを1個生成するためdo-whileを使う
        do {
            node->next = new ListNode(sum % 10);
            node = node->next;
            sum /= 10;
        } while (sum);

        return dummy.next;
    }

private:
    unsigned long long toInteger(ListNode* node) {
        unsigned long long num = 0;
        unsigned long long place = 1;

        while (node) {
            num += node->val * place;

            // std::powを使うと浮動小数点数の精度の問題も生じる
            place *= 10;
            node = node->next;
        }

        return num;
    }
};