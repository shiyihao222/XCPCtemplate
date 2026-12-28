int n,m;
int v[N],w[N],s[N];
int dp[N][N]
void sol(){
	for(int i=1;i<=n;i++){//遍历n个物品 
		for(int j=0;j<=m;j++){//遍历体积 
			for(int k=0;k<=s[i]&&k*v[i]<=j;k++){//遍历数量 
				dp[i][j]=max(dp[i][j],dp[i-1][j-k*v[i]]+k*w[i]);
			}
		}
	}
	cout<<dp[n][m];
}
void sol(){
	for(int i=1;i<=n;i++){//遍历n个物品 
		for(int j=m;j>=0;j--){//遍历体积 
			for(int k=0;k<=s[i]&&k*v[i]<=j;k++){//遍历数量 
				dp[j]=max(dp[j],dp[j-k*v[i]]+k*w[i]);
			}
		}
	}
	cout<<dp[m];
}
