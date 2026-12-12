// ベーシックな解法：Stack + unordered_map
class Solution {
public:
    bool isValid(const string& s) {
        const unordered_map<char, char> open_to_close = {
            {'(', ')'},
            {'{', '}'},
            {'[', ']'}
        };

        stack<char> unclosed_brackets;

        for (char bracket : s) {
            if (open_to_close.contains(bracket)) {
                unclosed_brackets.push(bracket);
                continue;
            }

            // 空のStackに対してtop()を呼び出してはいけない
            if (unclosed_brackets.empty()) {
                return false;
            }

            // at()はoperator[]と異なり、新しい要素を挿入しない
            if (open_to_close.at(unclosed_brackets.top()) != bracket) {
                return false;
            }

            unclosed_brackets.pop();
        }

        return unclosed_brackets.empty();
    }
};

// 参考：対応する閉じ括弧をStackに積む方法
class Solution {
public:
    bool isValid(const string& s) {
        stack<char> expected_closings;

        for (char bracket : s) {
            switch (bracket) {
                case '(':
                    expected_closings.push(')');
                    break;
                case '{':
                    expected_closings.push('}');
                    break;
                case '[':
                    expected_closings.push(']');
                    break;
                default:
                    // 短絡評価により、空の場合はtop()を呼び出さない
                    if (expected_closings.empty() ||
                        expected_closings.top() != bracket) {
                        return false;
                    }

                    expected_closings.pop();
                    break;
            }
        }

        return expected_closings.empty();
    }
};

// 参考：閉じ括弧から開き括弧へのマッピング
class Solution {
public:
    bool isValid(const string& s) {
        const unordered_map<char, char> close_to_open = {
            {')', '('},
            {'}', '{'},
            {']', '['}
        };

        stack<char> unclosed_brackets;

        for (char bracket : s) {
            auto it = close_to_open.find(bracket);

            // 入力が6種類の括弧に限定されていることを利用する
            if (it == close_to_open.end()) {
                unclosed_brackets.push(bracket);
                continue;
            }

            if (unclosed_brackets.empty() ||
                unclosed_brackets.top() != it->second) {
                return false;
            }

            unclosed_brackets.pop();
        }

        return unclosed_brackets.empty();
    }
};

// 参考：stringをStackとして利用する
class Solution {
public:
    bool isValid(const string& s) {
        string expected_closings;

        for (char bracket : s) {
            if (bracket == '(') {
                expected_closings.push_back(')');
            } else if (bracket == '{') {
                expected_closings.push_back('}');
            } else if (bracket == '[') {
                expected_closings.push_back(']');
            } else {
                if (expected_closings.empty() ||
                    expected_closings.back() != bracket) {
                    return false;
                }

                expected_closings.pop_back();
            }
        }

        return expected_closings.empty();
    }
};

// 参考：再帰 + 明示的なStack
class Solution {
public:
    bool isValid(const string& s) {
        stack<char> expected_closings;
        return validate(s, 0, expected_closings);
    }

private:
    bool validate(const string& s, size_t index,
                  stack<char>& expected_closings) {
        if (index == s.size()) {
            return expected_closings.empty();
        }

        char bracket = s[index];

        if (bracket == '(') {
            expected_closings.push(')');
        } else if (bracket == '{') {
            expected_closings.push('}');
        } else if (bracket == '[') {
            expected_closings.push(']');
        } else {
            if (expected_closings.empty() ||
                expected_closings.top() != bracket) {
                return false;
            }

            expected_closings.pop();
        }

        // 末尾再帰だが、C++では末尾呼び出し最適化は保証されない
        return validate(s, index + 1, expected_closings);
    }
};

// 参考：再帰下降構文解析
// S -> C S | ε
// C -> (S) | {S} | [S]
class Solution {
public:
    bool isValid(const string& s) {
        size_t index = 0;

        // 入力全体を消費できたことも確認する
        return parseSequence(s, index) && index == s.size();
    }

private:
    bool consume(const string& s, size_t& index, char expected) {
        if (index == s.size() || s[index] != expected) {
            return false;
        }

        ++index;
        return true;
    }

    bool parseSequence(const string& s, size_t& index) {
        // S -> C S の右再帰をループに置き換える
        while (index < s.size()) {
            char bracket = s[index];

            if (bracket != '(' && bracket != '{' && bracket != '[') {
                break;
            }

            if (!parseChunk(s, index)) {
                return false;
            }
        }

        // S -> ε
        return true;
    }

    bool parseChunk(const string& s, size_t& index) {
        if (consume(s, index, '(')) {
            return parseSequence(s, index) && consume(s, index, ')');
        }

        if (consume(s, index, '{')) {
            return parseSequence(s, index) && consume(s, index, '}');
        }

        if (consume(s, index, '[')) {
            return parseSequence(s, index) && consume(s, index, ']');
        }

        return false;
    }
};

// 参考：テーブル駆動LL(1)構文解析
// S -> C S | ε
// C -> (S) | {S} | [S]
class Solution {
public:
    bool isValid(const string& s) {
        // 空文字列はε生成規則を表す
        const unordered_map<char, unordered_map<char, string>> parsing_table = {
            {
                'S', {
                    {'(', "CS"},
                    {'{', "CS"},
                    {'[', "CS"},
                    {')', ""},
                    {'}', ""},
                    {']', ""},
                    {'$', ""}
                }
            },
            {
                'C', {
                    {'(', "(S)"},
                    {'{', "{S}"},
                    {'[', "[S]"}
                }
            }
        };

        stack<char> symbols;
        symbols.push('$');
        symbols.push('S');

        size_t index = 0;

        while (!symbols.empty()) {
            char symbol = symbols.top();
            symbols.pop();

            // 1トークンの先読み
            char lookahead = index < s.size() ? s[index] : '$';

            if (symbol == '$') {
                return index == s.size();
            }

            // 終端記号の処理
            if (symbol != 'S' && symbol != 'C') {
                if (symbol != lookahead) {
                    return false;
                }

                ++index;
                continue;
            }

            // 非終端記号に適用する生成規則を選択する
            const auto& row = parsing_table.at(symbol);
            auto it = row.find(lookahead);

            if (it == row.end()) {
                return false;
            }

            const string& production = it->second;

            // 左端の記号から処理するため、逆順でStackに積む
            for (auto rit = production.rbegin();
                 rit != production.rend(); ++rit) {
                symbols.push(*rit);
            }
        }

        return false;
    }
};

// 参考：括弧の種類ごとのカウント（閉じる順序を保証できないため不正解）
class Solution {
public:
    bool isValid(const string& s) {
        int parentheses = 0;
        int braces = 0;
        int brackets = 0;

        for (char bracket : s) {
            switch (bracket) {
                case '(':
                    ++parentheses;
                    break;
                case ')':
                    --parentheses;
                    break;
                case '{':
                    ++braces;
                    break;
                case '}':
                    --braces;
                    break;
                case '[':
                    ++brackets;
                    break;
                case ']':
                    --brackets;
                    break;
            }

            if (parentheses < 0 || braces < 0 || brackets < 0) {
                return false;
            }
        }

        // ([)] のような不正な入力もtrueになってしまう
        return parentheses == 0 && braces == 0 && brackets == 0;
    }
};