#include<bits/stdc++.h>
#define N 100009
#define PII pair<int,int>
#define fi first
#define se second
#define pb push_back
#define bg begin
#define ed end
#define INF 0x3f3f3f3f
using namespace std;
int n,m;
struct node{
	int v,w;
};
vector<node> a[69];
int dp[69][32009];
void sol(){
	cin>>m>>n;
	for(int i=1;i<=n;i++){
		int v,p,q;
		cin>>v>>p>>q;
		if(q==0){
			a[i].pb({v,v*p});
		}else{
			a[q].pb({v,v*p});
		}
	}
	for(int i=1;i<=n;i++){
		//遍历前i组物品 
		for(int j=0;j<=m;j++){
			//遍历背包空间 
			dp[i][j]=dp[i-1][j];
			if(a[i].size()==0) continue;
			//选主件
			if(j>=a[i][0].v){
				int v=a[i][0].v,w=a[i][0].w;
				dp[i][j]=max(dp[i][j],dp[i-1][j-v]+w);
			}
			//选主件+附件1
			if(a[i].size()>=2&&j>=a[i][0].v+a[i][1].v){
				int v=a[i][0].v+a[i][1].v,w=a[i][0].w+a[i][1].w;
				dp[i][j]=max(dp[i][j],dp[i-1][j-v]+w);
			}
			//选主件+附件2
			if(a[i].size()>=3&&j>=a[i][0].v+a[i][2].v){
				int v=a[i][0].v+a[i][2].v,w=a[i][0].w+a[i][2].w;
				dp[i][j]=max(dp[i][j],dp[i-1][j-v]+w);
			}
			//选主件+附件1+附件2 
			if(a[i].size()>=3&&j>=a[i][0].v+a[i][1].v+a[i][2].v){
				int v=a[i][0].v+a[i][1].v+a[i][2].v,w=a[i][0].w+a[i][1].w+a[i][2].w;
				dp[i][j]=max(dp[i][j],dp[i-1][j-v]+w);
			}
		}
	}
	cout<<dp[n][m];
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	sol();
	return 0;
}
/*
1000 5
800 2 0
400 5 1
300 5 1
400 3 0
500 2 0
*/
