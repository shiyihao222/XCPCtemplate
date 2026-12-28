//=====中国剩余定理=====//
//EXCRT 
#define int long long 
// 返回 gcd(a,b)，并求出 ax+by=gcd 的一组解
int exgcd(int a, int b, int &x, int &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    int d = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return d;
}
// 方程组: x ≡ a[i] (mod m[i])
// 返回最小非负整数解，无解返回 -1
int excrt(vector<int> a, vector<int> m) {
    int n = a.size();
    int x = a[0], M = m[0];          // 当前合并结果: x ≡ x (mod M)
    
    for (int i = 1; i < n; i++) {
        // 合并 x ≡ a[i] (mod m[i])
        int c = ((a[i] - x) % m[i] + m[i]) % m[i];  // 右边常数项
        int k, y;
        int g = exgcd(M, m[i], k, y);  // M*k + m[i]*y = g
        if (c % g != 0) return -1;    // 无解
        int t = m[i] / g;
        k = k * (c / g) % t;          // 特解
        if (k < 0) k += t;
        x = x + M * k;                // 更新解
        M = M / g * m[i];             // 更新模数为 lcm(M, m[i])
        x = (x % M + M) % M;
    }
    return x;
}
