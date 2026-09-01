# Linked List Cycle

* 問題: https://leetcode.com/problems/linked-list-cycle/
* 言語: C++

## Step0

### 問題の理解

連結リストに循環が存在するか判定する問題。

`pos`は入力ではなく、LeetCode がテストケースを作るための内部情報。
実装では`head`のみを受け取り、`next`を辿って判定する。

循環とは、同じノード(`ListNode*`)に再び到達すること。
値(`val`)の重複ではない。

### 制約

- ノード数: `0 ～ 10^4`
- 追加メモリ制限はない（Follow-upで `O(1)`を求められる）
- `pos`は実装では使用しない

### 最初に気付いたこと

連結リストが思い浮かんだ。->nextで辿るのかな、と

### 3人の解答・コメント・AIから学んだこと

- 保存するのは `node->val` ではなく `ListNode*`
- `set` より `unordered_set` の方が用途に合う
- Floyd法は覚えるアルゴリズム。発明するものではない
- `while (fast != nullptr && fast->next != nullptr)` は `fast->next->next` を安全に読むため

一度訪れたノードを保存すれば判定できる。
必要なのは

- insert
- contains

の2操作だけなので、`unordered_set<ListNode*>` が素直。

計算量

| 方法 | 時間 | 空間 |
| ---- | ---- | ---- |
| set | O(nlogn) | O(n) |
| unordered_set | O(n) | O(n) |
| Floyd | O(n) | O(1) |

### 自分で実装してわかったこと
- `contains()` はC++20以降らしい
- `head == nullptr`の早期リターンは可読性のため。なくても動作は変わらない
- `while`の条件は安全性のため必須

### 覚えるポイント

- `pos`は入力ではない
- 同じ「値」ではなく同じ「ノード」を判定する
- 訪問済み管理は`unordered_set<ListNode*>`
- FloydはFast/Slow Pointerの基本形