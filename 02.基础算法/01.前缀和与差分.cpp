//-----前缀和-----//
/*对于序列求指定区间l,r的和
对序列a维护一个前缀和序列s
有s[i]=a[i]+s[i-1]
sum(l,r)=s[r]-s[l-1] 
*/ 
//-----二维前缀和-----//
/*s[i][j]=s[i-1][j]+s[i][j-1]-s[i-1][j-1]+a[i][j]
对于(x1,y1)(x2,y2)之间的矩形元素和为
sum=s[x2][y2]-s[x2][y1-1]-s[x1-1][y2]+s[x1-1][y1-1] 
*/ 
//-----一维差分-----//
/*处理多次对序列中某一区间加减 
对l-r内的所有元素加c
a[l]+=c,a[r+1]-=c;
sum[i]=sum[i-1]+a[i]
*/ 
int n,m;
int sum[N],a[N];//sum代表a的前缀和 
void sol(){
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		cin>>sum[i];
		a[i]=sum[i]-sum[i-1];
	}
	while(m--){
		int l,r,c;
		cin>>l>>r>>c;
		a[l]+=c;//让sum[l]后的所有sum都加c
		a[r+1]-=c;//仅加到r所以r+1后的减c 
	}
	for(int i=1;i<=n;i++){
		//前缀和公式-更新sum值 
		sum[i]=a[i]+sum[i-1];
	}
}
//-----二维差分-----//
/*对区间(a1,b1)到(a2,b2)加c
a[a1][b1]+=c a[a2+1][b2+1]+=c
a[a1][b2+1]-=c a[a2+1][b1=-=c
sum[i][j]=sum[i-1][j]+sum[i][j-1]-sum[i-1][j-1]+a[i][j]
*/ 
