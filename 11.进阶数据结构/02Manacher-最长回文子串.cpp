#include <bits/stdc++.h>
using namespace std;

/* Manacher 算法
 * 返回原串 s 的最长回文子串
 * 复杂度：O(n) 时间，O(n) 空间
 */
string manacher(const string &s) {
    if (s.empty()) return "";

    // 1. 构造新串 t = "^#a#b#b#a#$"
    string t = "^#";
    for (char c : s) t += c, t += '#';
    t += '$';
    int n = t.size();

    vector<int> p(n, 0);   // p[i]：以 t[i] 为中心的回文半径
    int C = 0, R = 0;      // 当前最右回文中心及右边界

    // 2. 主循环
    for (int i = 1; i < n - 1; ++i) {
        int mir = 2 * C - i;
        if (i < R) p[i] = min(R - i, p[mir]);
        while (t[i + p[i] + 1] == t[i - p[i] - 1]) ++p[i];
        if (i + p[i] > R) C = i, R = i + p[i];
    }

    // 3. 提取答案
    int maxLen = 0, center = 0;
    for (int i = 1; i < n - 1; ++i)
        if (p[i] > maxLen) maxLen = p[i], center = i;

    int start = (center - maxLen) / 2;
    return s.substr(start, maxLen);
}

/* ----- 以下为例行测试 ----- */
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    while (cin >> s) {
        cout << manacher(s) << '\n';
    }
    return 0;
}
