#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int n, a[N];
int mx[N<<2], mn[N<<2];

void pushup(int p) {
    mx[p]=max(mx[p<<1],mx[p<<1|1]);
    mn[p]=min(mn[p<<1],mn[p<<1|1]);
}

void build(int p, int l, int r) {
    if (l==r) {mx[p]=mn[p]=a[l];return;}
    int mid = (l + r) >> 1;
    build(p << 1, l, mid);
    build(p << 1 | 1, mid + 1, r);
    pushup(p);
}

// 单点修改：a[pos] = v
void update(int p, int l, int r, int pos, int v) {
    if (l == r) { mx[p] = mn[p] = v; return; }
    int mid = (l + r) >> 1;
    if (pos <= mid) update(p << 1, l, mid, pos, v);
    else update(p << 1 | 1, mid + 1, r, pos, v);
    pushup(p);
}

// 查询 [ql, qr]，返回 {最大, 最小}
pair<int,int> query(int p, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return {mx[p], mn[p]};
    int mid = (l + r) >> 1;
    if (qr <= mid) return query(p << 1, l, mid, ql, qr);
    if (ql > mid) return query(p << 1 | 1, mid + 1, r, ql, qr);
    auto L = query(p << 1, l, mid, ql, qr);
    auto R = query(p << 1 | 1, mid + 1, r, ql, qr);
    return {max(L.first, R.first), min(L.second, R.second)};
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
    build(1, 1, n);

    auto ans = query(1, 1, n, 1, n);
    printf("%d %d\n", ans.first, ans.second);

    update(1, 1, n, 3, 10);        // a[3] = 10
    ans = query(1, 1, n, 2, 5);
    printf("%d %d\n", ans.first, ans.second);
}
