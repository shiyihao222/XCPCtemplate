/*Tarjan求强连通分量 
树边：向前深搜过程中的路径边
回边：深搜时搜到之前搜过且未确定强连通分量的边（确定了强连通分量的边为弃边）
dfn[] 表示第一次搜到该点时的序号
low[] 表示该点能够到达的点中 使用回边能回到的最早的点
belong[] 该点属于第几个强联通分量
强连通分量一定包含一个环 
通过dfn和low来寻找当前节点能否到达的所有节点中能回到的最早的点
来判断当前是否成环 
*/
#include<bits/stdc++.h>
#define pb push_back
using namespace std;
int n,m;
vector<int> e[10009];
vector<int> scc[100009];
int dfn[10009];
int low[10009];
int belong[10009];
int dfnIdx=0;//遍历时的顺序编号 
int sccIdx;//强联通分量的编号 
stack<int> s;
void tarjan(int u,int pre){
	dfn[u]=++dfnIdx;
	low[u]=dfnIdx;
	s.push(u);
	for(int i=0;i<e[u].size();i++){
		int v=e[u][i];
		if(dfn[v]==-1){//如果是树边 
			tarjan(v,u);//先找当前点能到达的点中最早能够回到哪 
			low[u]=min(low[u],low[v]);//更新当前能否回到的最早的点 
		}else if(belong[v]==-1){//如果是回边 
			low[u]=min(low[u],dfn[v]);
		}
	}
	if(dfn[u]==low[u]){
		sccIdx++;
		//确定一个强连通分量 
		while(s.top()!=u){
			int v=s.top();
			s.pop();
			belong[v]=sccIdx; 
			scc[sccIdx].pb(v);
		}
		s.pop();
		belong[u]=sccIdx;
		scc[sccIdx].pb(u);
	}
}
bool flg[100009];//记录哪个强连通分量输出过 
void sol() {
	cin>>n>>m;
	memset(dfn,-1,sizeof(dfn));
	memset(low,-1,sizeof(low));
	memset(belong,-1,sizeof(belong));
	for(int i=1;i<=m;i++){
		int u,v;
		cin>>u>>v;
		if(u==v) continue;
		e[u].pb(v);
	}
	//图可能为不连通  
	for(int i=1;i<=n;i++){
		if(dfn[i]==-1) tarjan(i,0);
	}
	cout<<sccIdx<<'\n';
	for(int i=1;i<=n;i++){
		//如果该点所在的强连通分量 
		if(flg[belong[i]]==0){
			sort(scc[belong[i]].begin(),scc[belong[i]].end());
			for(int j=0;j<scc[belong[i]].size();j++){
				cout<<scc[belong[i]][j]<<" ";
			}
			cout<<'\n';
			flg[belong[i]]=1;
		}
	}
}
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(0);
	sol();
	return 0;
}
/*
6 8
1 2
1 5
2 6
5 6
6 1
5 3
6 4
3 4

*/
//=====Tarjan入度出度问题=====//
/*367. 学校网络
先通过Tarjan求强连通分量缩点
第一问 
缩点后DAG图中入度为0的scc点一定需要增加次数
入度不为0的scc一定有别的scc能够到达 
第二问 
强连通分量中的点入度和出度均不为0 
选择max(入度为0的scc数量,出度为0的scc数量)
每次添加边时选择一个入度为0的scc和一个出度为0的scc
最终一定可以化为0
特例：
当整张图是一个scc时输出1 0 
*/
int n,m;
int dfn[N],low[N];
int dfnIdx;
vector<int> e[N];
int belong[N];
vector<int> sccarr[N];
int sccIdx;
stack<int> s;
void tarjan(int u,int pre){
	dfn[u]=low[u]=++dfnIdx;
	s.push(u);
	for(int i=0;i<e[u].size();i++){
		int v=e[u][i];
		if(dfn[v]==0){//树边 
			tarjan(v,u);
			low[u]=min(low[u],low[v]);
		}else if(belong[v]==0){//回边 
			low[u]=min(low[u],dfn[v]);
		}
	}
	if(dfn[u]==low[u]){
		sccIdx++;
		while(s.top()!=u){
			belong[s.top()]=sccIdx;
			sccarr[sccIdx].pb(s.top());
			s.pop();
		}
		belong[s.top()]=sccIdx;
		sccarr[sccIdx].pb(s.top());
		s.pop();
	}
} 
int sccin[N],sccout[N];
void sol() {
	cin>>n;
	for(int i=1;i<=n;i++){
		int t;
		while(1){
			cin>>t;
			if(t==0) break;
			e[i].pb(t);
		}
	}
	for(int i=1;i<=n;i++){
		if(dfn[i]==0) tarjan(i,0);
	}
	//如果只有一个强连通分量 
	if(sccIdx==1){
		cout<<1<<'\n'<<0;
		return ;
	}
	for(int i=1;i<=n;i++){
		for(int j=0;j<e[i].size();j++){
			int v=e[i][j];
			if(belong[i]!=belong[v]){
				sccin[belong[v]]++;
				sccout[belong[i]]++;
			}
		}
	}
	int incnt=0,outcnt=0;//入度为0的强连通分量个数和出度个数 
	for(int i=1;i<=sccIdx;i++){
		if(sccin[i]==0) incnt++;
		if(sccout[i]==0) outcnt++;
	}
	cout<<incnt<<'\n';
	cout<<max(incnt,outcnt);
}
/*
10
2 0
3 0
4 0
5 0
6 0
7 0
8 0
9 0
10 0
1 0

ans:
1 
0
*/
//=====Tarjanq求欧拉回路=====//
/*
给定 N
 个点 M
 条边的无向图，求一条路径，从节点 1
 出发，最后回到节点 1
，并且满足每条边恰好被沿着正、反两个方向分别经过一次。

若有多种方案，输出任意一种即可。
*/
int n,m;
vector<int> e[10009];
int dfn[40009];
int dfnIdx;
void dfs(int u,int pre){
	dfn[u]=++dfnIdx;
	for(auto v:e[u]){
		if(v==pre) continue;
		if(dfn[v]==0){//树边
			cout<<v<<'\n';
			dfs(v,u);
			cout<<u<<'\n';
		}else if(dfn[v]>dfn[u]||u==v){//回边 
			cout<<v<<'\n';
			cout<<u<<'\n';
		} 
	}
}

