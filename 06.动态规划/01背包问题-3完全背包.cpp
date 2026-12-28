int n,m;
int v[1009],w[1009]; 
int dp[1009];
void dp_3(){
	for(int i=1;i<=n;i++){
		for(int j=0;j<=m;j++){
			for(int k=0;k*v[i]<=j;k++){
				dp[i][j]=max(dp[i-1][j],dp[i-1][j-k*v[i]]+k*w[i]);
			}
		}
	}
	cout<<dp[n][m];
}
void dp_2(){
	for(int i=1;i<=n;i++){
		for(int j=0;j<=m;j++){
			if(j>=v[i]) dp[i][j]=max(dp[i-1][j],dp[i][j-v[i]]+w[i]);
			else dp[i][j]=dp[i-1][j];
		}
	}
	cout<<dp[n][m];
}
void dp_1(){
	for(int i=1;i<=n;i++){
		for(int j=v[i];j<=m;j++){
			dp[j]=max(dp[j],dp[j-v[i]]+w[i]);
		}
	}
	cout<<dp[m];
}
