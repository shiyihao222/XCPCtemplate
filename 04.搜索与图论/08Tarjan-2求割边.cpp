/*Tarjan求割边 
割边定义：删去这条边后整个图的连通分量增加
与求强连通分量相同思路，用dfn和low
如果某条边对应u，v有
low[v]<dnf[u]则v通过回边无法回到u以及u更早的点 
则删去这条边后v后的所有点无法回到u以及u更早的点
则这条边是割边 
*/
#include<bits/stdc++.h>
#define pb push_back
#define PII pair<int,int>
#define fi first
#define se second
using namespace std;
int n,m;
int dfn[500009],low[500009];
int dfnIdx;
vector<PII> e[500009];//{编号，v} 
vector<int> cute;
void tarjan(int u,int pree){
	dfn[u]=low[u]=++dfnIdx;
	for(int i=0;i<e[u].size();i++){
		int v=e[u][i].se;
		if(e[u][i].fi==pree) continue;//不能使用来的边 
		if(dfn[v]==0){//如果是树边 
			tarjan(v,e[u][i].fi);
			low[u]=min(low[u],low[v]);
			//判断割边 
//			if(low[v]>dfn[u]) cute.pb(e[u][i].fi);
		}else if(dfn[v]<dfn[u]){//回边 
			low[u]=min(low[u],dfn[v]);
		}
	}
	//统一写法 如果下方构成环 则这条边是割边 
	if(dfn[u]==low[u]&&pree!=0)  cute.pb(pree);
}
void sol() {
	cin>>n>>m;
	for(int i=1;i<=m;i++){
		int u,v;
		cin>>u>>v;
		e[u].pb({i,v});
		e[v].pb({i,u});
	}
	for(int i=1;i<=n;i++){
		if(dfn[i]==0) tarjan(i,0);
	}
	sort(cute.begin(),cute.end());
	cout<<cute.size()<<'\n';
	for(int i=0;i<cute.size();i++){
		cout<<cute[i]<<" ";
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

*/
