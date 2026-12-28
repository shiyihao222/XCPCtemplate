//树状数组-二维前缀和 
int n,m;
int c[5009][5009];
int lowbit(int t){
	return t & -t;
}
void add(int x,int y,int k){
	for(int i=x;i<=n;i+=lowbit(i)){//二维更新 
		for(int j=y;j<=m;j+=lowbit(j)){
			c[i][j]+=k;
		}
	}
}
int sum(int x,int y){
	int rel=0;
	for(int i=x;i>=1;i-=lowbit(i)){
		for(int j=y;j>=1;j-=lowbit(j)){
			rel+=c[i][j];
		}
	}
	return rel;
}
int que_sum(int a1,int b1,int a2,int b2){
	//二维前缀和 
	return sum(a2,b2)-sum(a2,b1-1)-sum(a1-1,b2)+sum(a1-1,b1-1);
}
void sol(){
	cin>>n>>m;
	int t;
	while(cin>>t){
		if(t==1){
			int x,y,k;
			cin>>x>>y>>k;
			add(x,y,k);
		}else{
			int a1,a2,b1,b2;
			cin>>a1>>b1>>a2>>b2;
			cout<<que_sum(a1,b1,a2,b2)<<'\n';
		}
	}
}
