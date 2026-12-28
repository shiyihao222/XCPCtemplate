#include<bits/stdc++.h>
using namespace std;
int n,m,k;
struct node{
	int x,y,w;
}ed[10009];
int dis[10009],temp[10009];//temp为上一轮数据 保证数据仅更新k轮 
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	
	cin>>n>>m>>k;
	for(int i=1;i<=m;i++){
		cin>>ed[i].x>>ed[i].y>>ed[i].w;
	}
	memset(dis,0x3f,sizeof(dis));dis[1]=0;
	for(int i=1;i<=k;i++){//最多只更新k次 若无更新可break 
		memcpy(temp,dis,sizeof(dis)); 
		for(int j=1;j<=m;++j){
			int x=ed[j].x,y=ed[j].y,w=ed[j].w;
			dis[y]=min(dis[y],temp[x]+w);//更新为最小
		}
	}
	if(dis[n]>0x3f3f3f3f/2) cout<<"impossible";//dis[n]可能被中途节点更新 
	else cout<<dis[n];
	return 0;
 } 
