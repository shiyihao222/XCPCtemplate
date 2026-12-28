//背包问题 
/*
给定 n 件物品和一个容量为 m 的背包,
每件物品有体积v和价值w
求背包能装下的最大总价值。
*/
//-----01背包-----//
/*
dp[i][j]代表前i个商品体积为j的背包的最大价值 
*/
int n,m;    
int v[1009],w[1009]; 
int dp[1009][1009];
void dp(){
	for(int i=1;i<=n;i++){//遍历前n个物品
		for(int j=0;j<=m;j++){//遍历所有体积//如果当前体积可以放下第i个物品
		    if(j>=v[i]) dp[i][j]=max(dp[i-1][j],dp[i-1][j-v[i]]+w[i]);//取第i个物品和不取第i个物品 
		    else dp[i][j]=dp[i-1][j];
		}
	}
	cout<<dp[n][V];
} 
//空间压缩版 
int dp[1009]; 
void  dp(){
	for(int i=1;i<=n;i++){//遍历n个物品 
		for(int j=m;j>=v[i];j--){ 
			dp[j]=max(dp[j],dp[j-v[i]]+w[i]);
		}
	}
	cout<<dp[V];
}

