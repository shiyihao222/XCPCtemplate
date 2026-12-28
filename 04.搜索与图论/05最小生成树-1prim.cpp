#include<bits/stdc++.h>
using namespace std;
int n,m;
int g[509][509];
int dis[509],st[509];//dis[i]为i距离当前集合的距离 
void prim(){
	memset(dis,0x3f,sizeof(dis)); dis[1]=0;
	int rel=0;
	for(int i=1;i<=n;i++)//循环n遍
	{
		int t=-1;//寻找距离集合最近的点
		for(int j=1;j<=n;j++){
			if(!st[j]&&(t==-1||dis[t]>dis[j])){//该点没有加入集合并且更优 
				t=j;
			}
		}
		if(dis[t]==0x3f3f3f3f){//如果当前集合无法到达其他点 则不存在答案 
			cout<<"impossible";
			return ;
		}
		rel+=dis[t];//加上集合到该点的距离 
		st[t]=1;//将该点加入集合 
		for(int j=1;j<=n;j++){
			dis[j]=min(dis[j],g[t][j]);//更新最短距离 
		}
	}
	cout<<rel; 
}
int main()
{
	ios::sync_with_stdio(false );
	cin.tie(0);
	cin>>n>>m;
	memset(g,0x3f,sizeof(g));
	for(int i=1;i<=m;i++){
		int x,y,z;cin>>x>>y>>z;
		g[x][y]=min(g[x][y],z);
		g[y][x]=min(g[y][x],z);
	}
	prim();
	return 0;
 } 
