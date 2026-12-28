//-----递推式-----//
//c(a,b) = c(a-1,b)+c(a-1,b-1); 
const int mod = 1e9+7;
int c[N][N];
void init(){
	for(int i=0;i<N;i++){
		for(int j=0;j<=i;j++){
			if(!j) c[i][j]=1;//c(n,0)=1; 
			else c[i][j]=(c[i-1][j]+c[i-1][j-1])%mod;
		}
	} 
}
//-----预处理阶乘及逆元-----//
/*
c(n,m) = n!/(m!*(n-m)!) = n!*m!^-1*(n-m)!-1; 
*/
const int N = 100001,mod = 1e9+7;
int fact[N];// 存阶乘	
int infact[N]//存阶乘逆元 q_pow(a,mod-2,mod);
int q_pow(int a,int k,int p){
	int rel=1;
	while(k){
		if(k&1) rel = rel*a%p;
		k>>=1;
		a = a*a%p;
	}
	return rel;
} 
void init(){
	fact[0]=infact[0]=1;
	for(int i=1;i<=N;i++){
		fact[i]=fact[i-1]*i%p;
		infact[i]=infact[i-1]*q_pow(i,mod-2,mod);
	}
}
int get_ans(int a,int b){
	return fact[a]*infact[b]%mod*infact[a-b]%mod;
}
//-----lucas定理-----//
/*p为素数的情况下 
C(n, m) = C(n % p, m % p) * C(n / p, m / p) (mod p)
*/ 
int q_pow(int a,int k,int p){
	int rel=1;
	while(k){
		if(k&1) rel= rel*a%p;
		k>>=1;
		a = a*a%p;
	}
	return rel;
}
//C(a,b) = (b+1*b+2*...a)/(1*2...a-b)
int C(int a,int b,int p){//组合数学公式 
	if(a<b) return 0;
	int rel=1;
	for(int i=a,j=1;i>b;i--,j++){
		rel = rel*i%p;
		rel = rel*q_pow(j,p-2,p)%p;
	}
	return rel;
}
int lucas(int a,int b,int p){
	if(a<p&&b<p) return C(a,b,p);//正常计算 
	return C(a%p,b%p,p)%p *lucas(a/p,b/p,p)%p;
}
//-----分解质因数-----//
/*
对求C(a,b) = a!/(b!*(a-b))
计算包含的质因数及其次数再相乘
count(p) = count(a!,p)-count(b!,p)-count((a-b)!,p)
勒让德公式 count(n!,p)=n/p+n/p^2+...
*/ 
int prm[N],k=0;
bool notp[N*N+9];
void init(){
	//素数筛 
	int n=5000;
	notp[1]=1;
	for(int i=2;i<=n;i++){
		if(!notp[i]) prm[++k]=i;
		for(int j=1;prm[j]<=n/i;j++){
			notp[i*prm[j]]=1;
			if(i%prm[j]==0) break;
		}
	}
}
int get(int n,int p){
	//获取n!中质数p的次数
	int rel=0;
	while(n){
		rel+=n/p;
		n/=p;//k为运行次数时相当于n/p^k 
	}
	return rel; 
}
vector<int> mul(vector<int> a,int b){
	//高精度大数乘小数 
	vector<int> c;
	int t=0;
	for(int i=0;i<a.size();i++){
		t+=a[i]*b;
		c.push_back(t%10);
		t/=10;
	}
	while(t){
		c.push_back(t%10);
		t/=10;
	}
	return c;
}
void sol(int a,int b){
	vector<int> rel;
	rel.push_back(1);
	for(int i=1;i<=k;i++){
		int p=prm[i];
		int cnt=get(a,p)-get(b,p)-get(a-b,p);
		for(int j=1;j<=cnt;j++){//计算p的cnt次幂 
			rel = mul(rel,p);
		}
	}
	for(int i=rel.size()-1;i>=0;i--){
		cout<<rel[i];
	}
} 
//-----杂项-----//
/*
1*c(n,1)+2*c(n,2)+3*c(n,3)+...+n*c(n,n)=n*2^(n-1)
k*C(n,k)=n*C(n-1,k-1)
*/ 
