#include<bits/stdc++.h>
#define PII pair<int,int>
#define fi first
#define se second
#define pb push_back
#define bg begin
#define ed end
#define INF 0x3f3f3f3f
#define N 100009
#define all(x) (x).begin(),(x).end()
#undef x1
#undef x2
#undef y1
#undef y2
#define int long long 
using namespace std;
int n1,n2,m;
vector<int> e[N];
int n, m;
int w[N][N];      // 权值矩阵
int match[N];     // 右部点 j 匹配左部点 match[j]，0 表示未匹配
int ast[N];       // 左部点是否在交错树中（记录用）
int bst[N];       // 右部点是否在交错树中（核心标记）
int la[N];        // 左部顶标
int lb[N];        // 右部顶标（原写 lb[n] 已改为 lb[N]）
int slack[N];     // 松弛量：min{la[i]+lb[j]-w[i][j]}，i 在交错树中
int pre[N];       // 右部点在交错树上的前驱（记录右部点编号）

void bfs(int k) {
    memset(ast, 0, sizeof(ast));
    memset(bst, 0, sizeof(bst));
    memset(pre, 0, sizeof(pre));
    fill(slack + 1, slack + m + 1, INF);

    int py = 0;          // 当前右部点，0 为虚拟起点
    match[0] = k;        // 虚拟点 0 连接左部点 k

    while (true) {
        bst[py] = 1;                 // 右部点 py 加入交错树
        int i = match[py];           // 与 py 配对的左部点（py=0 时为 k）
        ast[i] = 1;                  // 左部点 i 也进入交错树

        int delta = INF;
        int px = 0;                  // 下一个要拉进交错树的右部点

        for (int j = 1; j <= m; ++j) {
            if (bst[j]) continue;    // 已在交错树中，跳过
            int tmp = la[i] + lb[j] - w[i][j];
            if (tmp < slack[j]) {    // 更新最小松弛量
                slack[j] = tmp;
                pre[j] = py;         // j 是由 py 这条路径扩展来的
            }
            if (slack[j] < delta) {  // 找全局最小 slack
                delta = slack[j];
                px = j;
            }
        }

        // 调整顶标：树内左-右+，树外 slack-
        for (int j = 0; j <= m; ++j) {
            if (bst[j]) {
                la[match[j]] -= delta;
                lb[j] += delta;
            } else {
                slack[j] -= delta;
            }
        }

        py = px;                     // 把 px 拉进交错树
        if (match[py] == 0) break;   // py 未匹配，找到增广路终点
    }

    // 回溯：沿 pre 链翻转匹配状态
    while (py) {
        match[py] = match[pre[py]];
        py = pre[py];
    }
}

int km() {
    memset(match, 0, sizeof(match));
    memset(lb, 0, sizeof(lb));
    // 初始化左部顶标为每行最大权值
    for(int i=1;i<=n;i++){
        la[i]=-INF;
        for(int j=1;j<=m;j++){
			la[i]=max(la[i],w[i][j]);
		} 
    }

    for(int i=1;i<=n;i++){
    	bfs(i); 
	} 
    int res=0;
    for (int j=1;j<=m;++j)
        if (match[j]) res += w[match[j]][j];
    return res;
}
void sol() {
	
}
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(0);
	sol();
	return 0;
}