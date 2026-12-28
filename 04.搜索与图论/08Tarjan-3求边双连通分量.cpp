/*边双连通分量 
定义：删去子图中的任意一条边不影响其连通性
上述定义可转化为子图内部无割边
则可用判断割边来构建边双连通分量 
但若整个图为边双连通分量则无法使用割边判断
可转化为dfn[u]==low[u]来求 
即下方的点构成一个环 
*/
#include<bits/stdc++.h>
#define PII pair<int,int>
#define fi first
#define se second
#define pb push_back
#define bg begin
#define ed end
#define INF 0x3f3f3f3f
#define int long long 
#define N 500009
#define M 2000009
using namespace std;
int n,m;
vector<PII> e[N];
int dfn[N],low[N];
int dfnIdx;
stack<int> s;
vector<int> ans[N];
int ansIdx;
void tarjan(int u,int pree){
	dfn[u]=low[u]=++dfnIdx;
	s.push(u);
	for(int i=0;i<e[u].size();i++){
		int v=e[u][i].se;
		if(e[u][i].fi==pree) continue;
		if(dfn[v]==0){//树边 
			tarjan(v,e[u][i].fi);
			low[u]=min(low[u],low[v]);
		}else {//回边 
			low[u]=min(low[u],dfn[v]);
		}
	}
	//下方的点构成一个环 
	if(dfn[u]==low[u]){
		ansIdx++;
		while(s.size()&&s.top()!=u){
			ans[ansIdx].pb(s.top());
			s.pop();
		}
		ans[ansIdx].pb(s.top());
		s.pop();
	}
}
void sol() {
	cin>>n>>m;
	for(int i=1;i<=m;i++){
		int u,v;
		cin>>u>>v;
		if(u==v) continue;
		e[u].pb({i,v});
		e[v].pb({i,u});
	}
	for(int i=1;i<=n;i++){
		if(dfn[i]==0) tarjan(i,0);
	}
	cout<<ansIdx<<'\n';
	for(int i=1;i<=ansIdx;i++){
		cout<<ans[i].size()<<" ";
		for(int j=0;j<ans[i].size();j++){
			cout<<ans[i][j]<<" ";
		}
		cout<<'\n';
	}
}
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(0);
	sol();
	return 0;
}
/*
qui:
7 8
1 3
2 4
3 5
2 5
6 4
2 5
6 3
2 7
ans:
3
1 1
5 2 5 3 6 4
1 7

qui:
5 3
1 2
2 3
1 3
ans:
3
3 1 3 2
1 4
1 5
*/

