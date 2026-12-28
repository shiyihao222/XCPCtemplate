#include<bits/stdc++.h>
using namespace std;
int n,m;
int f[100009];
struct node{
	int x,y,w;
}[200009];
bool cmp(node a,node b){
	return a.w<b.w;
}
int find(int t){//并查集寻找祖节点 
	if(t==f[t]) return t;
	else return f[t]=find(f[t]);
}
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin>>n>>m;
	for(int i=1;i<=m;i++){
		int x,y,z;cin>>x>>y>>z;
		e[i]={x,y,z};
	}
	sort(e+1,e+m+1,cmp);
	for(int i=1;i<=n;i++){//初始化并查集 
		f[i]=i;
	}
	int rel=0,cnt=0;
	for(int i=1;i<=m;i++){
		int x=e[i].x,y=e[i].y,w=e[i].w;
		x=find(x);y=find(y);
		if(x!=y){//如果x,y不在同一个集合 则合并为同一个 
			cnt++;
			rel+=w;
			f[x]=y;//合并集合 
		}
	}
	if(cnt>=n-1){
		cout<<rel;
	}else{
		cout<<"impossible";
	}
	return 0;
}
