/*点双连通分量
定义：删去其中任意一个点不影响子图其他点的连通性 
求点双连通分量只需要求low[v]>=dfn[u]
一定有内部无割点 
无需判断其是否为割点
 */ 
#include<bits/stdc++.h>
#define PII pair<int,int>
#define fi first
#define se second
#define pb push_back
#define bg begin
#define ed end
#define INF 0x3f3f3f3f
#define N 500009
using namespace std;
int n,m;
int dfn[N],low[N];
int dfnIdx;
vector<PII> e[N];
stack<int> s;
vector<int> ans[2*N];//注意点双的数量 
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
			if(low[v]>=dfn[u]){//可能为割点 
				ans[++ansIdx].pb(u);//不弹出u但放入u 
				while(s.top()!=v){
					ans[ansIdx].pb(s.top());
					s.pop();
				}
				ans[ansIdx].pb(v);
				s.pop();
			}
		}else{
			low[u]=min(low[u],dfn[v]);
		}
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
		if(e[i].size()==0){//如果是孤立点则也是点双 
			ans[++ansIdx].pb(i);
		}
	}
	cout<<ansIdx<<'\n';
	for(int i=1;i<=ansIdx;i++){
		cout<<ans[i].size()<<' ';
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
2 7 2
5 5 2 4 6 3
2 3 1
*/
