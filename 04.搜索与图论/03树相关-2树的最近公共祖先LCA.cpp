/*最近公共祖先LCA 
倍增法求LCA
depth[] 节点的深度
up[i][k] i节点向上跳2^k步的节点
1. 先把u，v跳到同一深度
此时直接计算u需要跳的深度 
利用二进制优化 
2. 同时向上跳 
此时 u，v高度相同
所以当2^k大于LCA(u,v)的高度时 u，v的祖先相同
所以不会多跳转 
*/
const int LOG=20;
int n,m,s;
int depth[N];
vector<int> e[N];
int up[N][20]; 
// DFS 预处理 depth 和 up[0][v]
void dfs(int u, int fa) {
	//更新up 
    up[u][0]=fa;
    for(int k=1;k<20;k++) {
    	//向前走2^k == 2^(k-1) * 2^(k-1) 
        up[u][k]=up[up[u][k-1]][k-1];
    }
    //更新depth 
    for (int v:e[u]) {
        if (v==fa) continue;
        depth[v]=depth[u]+1;
        dfs(v, u);
    }
}
// 倍增求 LCA
int lca(int u, int v) {
	//先保证u更深 然后让u慢慢向上跳 
    if (depth[u] < depth[v]) swap(u, v);
    // 1. 将 u 提升到与 v 同一深度
    int diff = depth[u] - depth[v];//二进制分解 
    for (int k = LOG - 1; k >= 0; k--) {
        if (diff >> k & 1) {//如果 深度的2^k位为1 就跳 
            u = up[u][k];
        }
    }
    if (u == v) return u;
    // 2. 同时向上跳 
    //在相同深度时LCA上的祖先一定相同 所以不同才向上跳 
    for (int k = LOG - 1; k >= 0; k--) {
        if (up[u][k] != up[v][k]) {
            u = up[u][k];
            v = up[v][k];
        }
    }
    return up[u][0];
}
void sol() {
	cin>>n>>m>>s;
	for(int i=1;i<=n-1;i++){
		int u,v;
		cin>>u>>v;
		e[u].pb(v);
		e[v].pb(u);
	} 
	//预处理数组 
	dfs(s,0);
	while(m--){
		int a,b;
		cin>>a>>b;
		cout<<lca(a,b)<<'\n';
	}
}
