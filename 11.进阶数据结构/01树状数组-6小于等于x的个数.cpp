/*给定n个数和m个询问l，r，x
求区间l,r中小于x的个数 
树状数组维护值域内x个数 
遍历每一条扫描线
并把下标小于当前线的值加入树状数组中
此时树状数组存储值为区间1-pox中每个数的个数
sum(x)返回区间1-pox中小于等于x的个数
对于每个询问答案为[1-r]时sum(r)-[1-(l-1)]时的sum(l-1) 
*/ 
int n,m;
//一维树状数组 
int a[N],c[N]; 
int lowbit(int t){
	return t&-t;
}
void add(int pox,int x){
	for(int i=pox;i<=2000000;i+=lowbit(i)){
		c[i]+=x;
	}
}
int sum(int pox){
	int rel=0;
	for(int i=pox;i>=1;i-=lowbit(i)){
		rel+=c[i];
	}
	return rel;
}
//扫描线记录每一条线 
struct node{
	int pox,idx,k,x;
	//pox：扫描线下标
	//idx：问题编号
	//k：-1表示l-1，1表示r
	//x为当前询问的x 
	bool operator<(node t){
		return pox<t.pox;
	}
};
//记录答案 
int ans[N]={0};
void sol() {
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		cin>>a[i];
	}
	vector<node> q;
	for(int i=1;i<=m;i++){
		int l,r,x;
		cin>>l>>r>>x;
		//计算答案时左区间减，右区间加 
		q.pb({l-1,i,-1,x});
		q.pb({r,i,1,x});
	}
	sort(q.bg(),q.ed());
	int cur=0;
	for(int i=0;i<q.size();i++){
		node t=q[i];
		//将扫描线左侧的值都加入树状数组中 
		while(cur<t.pox){
			add(a[++cur],1);
		}
		//计算答案 
		ans[t.idx]+=t.k*sum(t.x);
	}
	for(int i=1;i<=m;i++){
		cout<<ans[i]<<'\n';
	}
}
