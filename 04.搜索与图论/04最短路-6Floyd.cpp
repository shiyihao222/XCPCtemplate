#include<bits/stdc++.h>
using namespace std;
const int N=209;
int n,m,k;
int d[N][N];//d[i][j]为从i到j的最短距离 
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin>>n>>m>>k;
	
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			if(i==j) d[i][j]=0;
			else d[i][j]=0x3f3f3f3f;
		}
	}
	for(int i=1;i<=m;i++){
		int x,y,z;cin>>x>>y>>z;
		d[x][y]=min(d[x][y],z);//处理自环 
	}
	for(int k=1;k<=n;k++){//以k为中转节点 
		for(int i=1;i<=n;i++){
			if(d[i][k]==0x3f3f3f3f) continue;//如果当前点无法到达中转节点则跳过 
			for(int j=1;j<=n;j++){//遍历从i-j的路径 
				d[i][j]=min(d[i][j],d[i][k]+d[k][j]);//如果中赚更优则更新 
			}
		}
	}
	while(k--){
		int a,b;
		cin>>a>>b;
		if(d[a][b]>0x3f3f3f3f/2) cout<<"impossible\n";
		else cout<<d[a][b]<<'\n';
	}
	return 0;
}
