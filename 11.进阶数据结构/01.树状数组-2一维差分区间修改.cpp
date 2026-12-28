//树状数组-一维差分
//以下函数于一维前缀和版本相同 
int lowbit(int x){}
void add(int pox,int x){}
int sum(int pox){} 
/*
把原数组当前缀和
则差分数组的值为a[i]-a[i-1]
对区间(l,r)加上x时相当于
对差分数组l加上x
r+1减去x 
*/ 
void init(){
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		add(i,a[i]-a[i-1]);//把 
	}
	if(t==1){
		int x,y,k;
		cin>>x>>y>>k;
		//差分修改值 
		add(x,k);
		add(y+1,-k);
	}else{
		int x;
		cin>>x;
		cout<<sum(x)<<"\n";
	}
}
