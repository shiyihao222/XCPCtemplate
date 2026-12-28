/*399. 约翰的旅行
无向图求欧拉回路
一定满足每个点的度为偶数
证明：若有一个点度为奇数，要经过该点的所有边， 
则该点只能是起点或则终点，并且不能同时为起点和终点
注意要输出边  
*/
#include<bits/stdc++.h>
#define PII pair<int,int>
#define fi first
#define se second
#define pb push_back
#define bg begin
#define ed end
#define INF 0x3f3f3f3f
#define N 100009
#undef x1
#undef x2
#undef y1
#undef y2
#define int long long 
using namespace std;
int n,m;
vector<PII> e[50];
vector<int> path;
//=====欧拉回路=====// 
int vis[2000];//哪些边用过 
int cur[50];//当前弧优化 
void euler(int u){
	//每次访问时都只访问未访问的节点 
	for(int i=cur[u];i<e[u].size();i=cur[u]){
		int v=e[u][i].se,id=e[u][i].fi;
		cur[u]++;
		if(!vis[id]){
			vis[id]=1;
			euler(v);
			path.pb(id);
		} 
	}
} 
void sol() {
	int t=0;
	while(1){
		//初始化 
		n=0;m=0;
		int st=0;
		for(int i=1;i<=44;i++){
			e[i].clear();
		}
		memset(cur,0,sizeof(cur));
		path.clear();
		memset(vis,0,sizeof(vis));
		//输入 
		int x,y,z;
		while(1){
			cin>>x>>y; 
			if(m==0) st=min(x,y);//起点 
			if(x==0&&y==0){
				break;
			}
			cin>>z;
			e[x].pb({z,y});
			e[y].pb({z,x});
			n=max(n,max(x,y));
			m++;
		}
		if(m==0) break;//如果输入结束 
		int OK=1;//判断是否有度为奇数的点 
		for(int i=1;i<=n;i++){
			if(e[i].size()%2){
				OK=0;
				break;
			}
			//排序保证字典序 
			sort(e[i].begin(),e[i].end());
		}
		if(!OK){
			cout<<"Round trip does not exist.\n";
		}else{
			euler(st);
			reverse(path.begin(),path.end());
			for(auto id:path) cout<<id<<" ";
			cout<<'\n';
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
1 2 1
2 3 2
3 1 6
1 2 5
2 3 3
3 1 4
0 0
1 2 1
2 3 2
1 3 3
2 4 4
0 0
0 0
*/
