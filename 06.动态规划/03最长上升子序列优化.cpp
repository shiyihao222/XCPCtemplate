int a[100009];
int min_end[100009],idx;
//记录长度为i的上升子序列的结尾至少为几 
int f[100009];
//记录以i结尾的最长上升子序列的长度 
int ser(int t){
	int l=0,r=idx+1,mid;
	while(l+1!=r){
		mid=(l+r)>>1;
		if(min_end[mid]<t){
			l=mid;
		}else{
			r=mid;
		}
	}
	return r;
}
void sol() {
	int n;
	cin>>n;
	for(int i=1;i<=n;i++){
		cin>>a[i];
	}
	int ans=-1; 
	for(int i=1;i<=n;i++){
		int t=ser(a[i]);
		//找长度最长的且结尾严格小于当前值的下一个数的下标
		if(t==idx+1){
			//如果可以更新最大长度 
			min_end[++idx]=a[i];
			f[i]=idx;
		}else{
			//更新当前长度的最小结尾值 
			min_end[t]=min(min_end[t],a[i]);
			//更新当前答案 
			f[i]=t;
		}
		ans=max(ans,f[i]);
	}
	cout<<ans;
}
