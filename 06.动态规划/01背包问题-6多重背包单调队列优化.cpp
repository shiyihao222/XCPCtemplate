int n,m;
int v[10009],w[10009],s[10009];
int dp[2001][20001];
int q[20001];
void sol() {
	cin>>n>>m;
	
	for(int i=1; i<=n; i++) {
		cin>>v[i]>>w[i]>>s[i];
	}
	//遍历n个物品 
	for(int i=1;i<=n;i++){
		//遍历该物品体积的余数 
		for(int r=0;r<v[i];r++){
			int hh=0,tt=-1;
			//遍历当前余数时的体积 
			for(int j=r;j<=m;j+=v[i]){
				//清理队头不在窗口内的元素 
				while(hh<=tt&&j-q[hh]>s[i]*v[i]) hh++;
				//清理队尾比当前元素收益低的元素 
				while(hh<=tt&&dp[i-1][q[tt]]+(j-q[tt])/v[i] *w[i] < dp[i-1][j]) tt--;
				//将当前元素加入队列
                q[++tt]=j;
				dp[i][j]=dp[i-1][q[hh]]+(j-q[hh])/v[i] *w[i];
			} 
		} 
	}
	cout<<dp[n][m];
}
