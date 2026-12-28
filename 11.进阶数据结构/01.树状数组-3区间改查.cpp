//树状数组区间改查
/*
相对于差分版本实现区间求和
定义差分数组为d[]
则原数组的前k项和可以表示为
ans=(d[1])+(d[1]+d[2])+...+(d[1]+d[2]+...+d[k])
= k*d[1]+(k-1)*d[2]+...+d[k]
= ((k+1)-1)*d[1]+((k+1)-2)*d[2]+...+((k+1)-k)*d[k]
= (k+1)*∑d[i]-∑i*d[i]
则可以维护两个树状数组来实现 
*/ 
int n,m;
int a[N];
int c1[N],c2[N];
int lowbit(int t){
	return t & -t;
}
void add(int c[],int pox,int x){
	for(int i=pox;i<=n;i+=lowbit(i)){
		c[i]+=x;
	}
}
int sum(int c[],int pox){
	int rel=0;
	for(int i=pox;i>=1;i-=lowbit(i)){
		rel+=c[i];
	}
	return rel;
}
int qur_sum(int l,int r){
	return (r+1)*sum(c1,r)-sum(c2,r)-(l*sum(c1,l-1)-sum(c2,l-1));
}
void sol(){	
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		add(c1,i,a[i]-a[i-1]);//差分d[i] 
		add(c2,i,i*(a[i]-a[i-1]));//差分i*d[i] 
	}
	while(m--){
		int t;
		cin>>t;
		if(t==1){
			int l,r,k;
			cin>>l>>r>>k;
			add(c1,l,k);// 
			add(c1,r+1,-k);// 
			add(c2,l,l*k);// i*d[i] 
			add(c2,r+1,(r+1)*(-k));// 
		}else{
			int l,r;
			cin>>l>>r;
			cout<<qur_sum(l,r)<<'\n';
		}
	}
}
