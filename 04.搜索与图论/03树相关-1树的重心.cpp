#include<bits/stdc++.h>
using namespace std;
const int N=100009;
int n,ans=1e9;
int flg[N];
int idx,h[N],ed[2*N],ne[2*N];//h[i]为i节点指向的下一节点的下标 
void add(int a,int b){//在a的边插入b节点 
	 ed[++idx]=b;
	 ne[idx]=h[a];
	 h[a]=idx;
} 
int dfs(int t){//获取以t为根节点的连通块的数量 
	flg[t]=1;
	int sum=1;//除父节点外的所有连通块的数量 
	int rel=0;//对于t节点删除后的最大连通块数量 
	for(int i=h[t];i!=-1;i=ne[i]){
		if(!flg[ed[i]]){
			int x=dfs(ed[i]);
			rel=max(rel,x);
			sum+=x;
		}
	}
	rel=max(rel,n-sum);//判断父节点连通块数量 
	ans=min(rel,ans);//更新所有节点的答案 
	return sum;
}
int main()
{
	memset(ne,-1,sizeof(ne));
	memset(h,-1,sizeof(h));
	cin>>n;
	for(int i=1;i<=n-1;i++){
		int u,v;
		cin>>u>>v;
		add(u,v);
		add(v,u);
	}
	dfs(1);
	cout<<ans;
	return 0; 
 } 
