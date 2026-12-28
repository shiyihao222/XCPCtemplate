//树状数组-一维前缀和
/* 
将数组从中间分成两部分
左边部分的最右侧的值为左边部分的和
右边部分的最右侧的值为所有的和 
在树状数组中c[i]的值为从下标i-lowbit(i)到下标i的和 
所以有增加i的值时增加i+lowbit(i)的值 
计算sum时
依次加上i的值和i-lowbit(i)的值 
*/ 
#define N 500009
int n; 
int a[N],c[N];
int lowbit(int x){
	return x&-x;
}
//给指定下标pox加上x 
void add(int pox,int x){
	for(int i=pox;i<=n;i+=lowbit(i)){
		c[i]+=x;
	}
}
//查询从下标1到下标pox的和
int sum(int pox){
	int rel=0;
	for(int i=pox;i>=1;i-=lowbit(i)){
		rel+=c[i];
	}
	return rel;
} 
//获取区间l,r的和 
int sum_lr(int l,int r){
	return sum(r)-sum(l-1);
}
//初始化：依次使用add即可 
void init(){
	cin>>n;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		add(i,a[i]);
	}
}

