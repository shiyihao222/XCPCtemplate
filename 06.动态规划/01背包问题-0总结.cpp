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
//-----分组背包-----//
/*
对所有物品分组-每组物品只能选一个
对把遍历物品改为遍历组
把对某一物品选或不选改为组内物品 选或不选
即可改为01背包问题
*/ 
int n,m,k=0;//k为组的个数 
int dp[1009][1009];//dp[i][j]前i组中容量为j的最大价值 
vector<PII> ed[1009];//ed[i]代表第i组内的所有物品 
void sol(){
	cin>>m>>n;
	for(int i=1;i<=n;i++){
		int a,b,c;
		cin>>a>>b>>c;
		ed[c].push_back({a,b});
		k=max(k,c);
	}
	for(int i=0;i<=k;i++){
		//遍历所有组 
		for(int j=1;j<=m;j++){
			//遍历所有容量
			dp[i][j]=dp[i-1][j];
			//遍历组内所有物品讨论要或不要取最大值 
			for(int l=0;l<ed[i].size();l++){
				if(j-ed[i][l].fi>=0){
					dp[i][j]=max(dp[i][j],dp[i-1][j-ed[i][l].fi]+ed[i][l].se);
				}
			}
		}
	}
	cout<<dp[k][m];
}
//-----完全背包-----//
/*
每个物品可以选无限次
对于第i号物品
选择k个物品时相当于在k-1个的基础上加上1个
而选k-1的情况为dp[i][j-v[i]]
则状态转移方程:dp[i][j]=max(dp[i][j],dp[i][j-v[i]]+w[i]);
*/ 
int n,m;
int v[1009],w[1009];
int dp[1009][1009];
void sol() {
	cin>>n>>m;
	for(int i=1; i<=n; i++) {
		cin>>v[i]>>w[i];
	}
	for(int i=1; i<=n; i++) {
		//遍历n个物品
		for(int j=0; j<=m; j++) {
			//遍历m个体积
			dp[i][j]=dp[i-1][j];
			if(j-v[i]>=0){
                //注意dp[i][]而非dp[i-1][]
                //考虑遍历当前物品已经选过k个的情况
				dp[i][j]=max(dp[i][j],dp[i][j-v[i]]+w[i]);
			}
		}
	}
	cout<<dp[n][m]<<'\n';
}
//-----多重背包-----//
/*
每个物品有数量限制
二进制优化版
可以将物品限制k分解为二的幂相加即可变为01背包问题
从0-k的所有数均可由(1,2,4,8...)相加得到
所以可以将i号物品k个的问题转变为:(v[i],w[i]),(2*v[i],2*w[i]),(4*v[i],4*w[i])...的01背包问题 
*/ 
int n,m,idx;//idx为二进制拆分后的物品数量
int v[10009],w[10009];
int dp[40001];
void sol() {
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		int a,b,c;
		cin>>a>>b>>c;
        //从1开始拆分直到不够拆
		for(int k=1;k<=c;k<<=1){
			w[++idx]=a*k;
			v[idx]=b*k;
			c-=k;
		}
        //将剩下的也加入
		if(c>=1){
			w[++idx]=a*c;
			v[idx]=b*c;
		}
	}
    //01背包的空间压缩版本
	for(int i=1;i<=idx;i++){
		for(int j=m;j>=0;j--){
			if(j-v[i]>=0) dp[j]=max(dp[j],dp[j-v[i]]+w[i]);
		}
	}
	cout<<dp[m];
}
//单调队列优化
 
