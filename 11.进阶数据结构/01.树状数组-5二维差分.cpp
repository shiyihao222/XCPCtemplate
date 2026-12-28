//树状数组二维改查
/*
sum(x,y)表示从(1,1) 到 (x,y)的和 
sum(x,y)=∑∑a[i][j]
=∑∑∑∑d[i][j]
=∑∑(d[1][1]+d[1][2]+...+d[1][j]+
	d[2][1]+d[2][2]+...+d[2][j]+
	...+
	d[i][1]+d[i][2]+...+d[i][j])
=∑d[1][1]
*/ 
#define int long long
#define N 3009
int n,m;
int tr1[N][N];
int tr2[N][N];
int tr3[N][N];
int tr4[N][N];
int lowbit(int t){
	return t&-t;
}
void add(int x,int y,int val){
	for(int i=x;i<=n;i+=lowbit(i)){
		for(int j=y;j<=m;j+=lowbit(j)){
			tr1[i][j]+=val;
			tr2[i][j]+=x*val;
			tr3[i][j]+=y*val;
			tr4[i][j]+=x*y*val;
		}
	}
}
//二维差分更改值 
void reg_add(int x1,int y1,int x2,int y2,int val){
	add(x1,y1,val);
	add(x1,y2+1,-val);
	add(x2+1,y1,-val);
	add(x2+1,y2+1,val);
}
//计算从(1,1)到(x,y)的和 
int sum(int x,int y){
	int s1=0,s2=0,s3=0,s4=0;
	for(int i=x;i>=1;i-=lowbit(i)){
		for(int j=y;j>=1;j-=lowbit(j)){
			s1+=tr1[i][j];
			s2+=tr2[i][j];
			s3+=tr3[i][j];
			s4+=tr4[i][j];
		}
	}
	return (x+1)*(y+1)*s1 - (x+1)*s3 - (y+1)*s2 + s4;
}
int reg_sum(int x1,int y1,int x2,int y2){
	int rel=0;
	return sum(x2,y2)-sum(x1-1,y2)-sum(x2,y1-1)+sum(x1-1,y1-1);
}
void sol(){
	char t;
	cin>>t;
	cin>>n>>m;
	while(cin>>t){
		if(t=='L'){
			int a,b,c,d,x;
			cin>>a>>b>>c>>d>>x;
			reg_add(a,b,c,d,x);
		}else{
			int a,b,c,d;
			cin>>a>>b>>c>>d;
			cout<<reg_sum(a,b,c,d)<<"\n";
		}
	}
}
signed main()
{
//	ios::sync_with_stdio(false);
//	cin.tie(0);
	sol();
	return 0;
}
