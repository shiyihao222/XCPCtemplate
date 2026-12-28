#include<bits/stdc++.h>
#define N 200009
using namespace  std;
int n,m;
int h[N],e[N],ne[N],idx=-1;
int col[N];//存储各个点的颜色 -1为未染色 0,1为两种颜色 
void add(int a,int b){
	e[++idx]=b;
	ne[idx]=h[a];
	h[a]=idx;
} 
bool dfs(int t,int c){//给点t染为c颜色 并检查邻接点 
	col[t]=c;
	for(int i=h[t];~i;i=ne[i]){
		int j=e[i];
		if(col[j]==-1){//如果当前点未染色 
			if(!dfs(j,c^1)) return false;//染色失败 
		}else{
			if(col[j]==c) return false;//邻接点颜色相同 
		}
	}
	return true; 
}
bool check(){
	memset(col,-1,sizeof(col));//初始化未未染色 
	for(int i=1;i<=n;i++){
		if(col[i]==-1){//如果当前点未染色 
			if(!dfs(i,0)) return false;//染色失败 
		}
	}
	return true;
}
int main()
{
	memset(h,-1,sizeof(h));
	cin>>n>>m;
	for(int i=1;i<=m;i++){
		int x,y;cin>>x>>y;
		add(x,y);add(y,x);
	}
	if(check()) cout<<"Yes";
	else cout<<"No";
	return 0;
}
