//------- 试除法判断是否为素数// 
bool is_prime(int t){
	if(t<2) return false;//1不是素数 
	for(int i=2;i<=t/i;i++){
		if(t%i==0) return false;
	}
	return true;
}
//-------试除法分解质因数-------// 
void get_div(int t){
	for(int i=2;i<=t/i;i++){//分解到只剩质数 
		if(t%i==0){//i是t的因子 i为底数 
			int cnt=0;//cnt为指数 
			while(t%i==0){
				cnt++;
				t/=i;
			}
			cout<<i<<" "<<cnt<<'\n';
		}
	}
	if(t!=1) cout<<t<<" "<<1<<'\n';//如果未分解完则输出剩余的质数 
	cout<<'\n'; 
	return ; 
}
//-------线性素数筛-------// 
int prm[N],k;//prm为素数集 
bool notp[N];//是否为合数 
void get_prm(int n){//欧拉筛 
	notp[1]=1;//1不是素数 
	for(int i=2;i<=n;i++){
		if(!notp[i]) prm[++k]=i;//如果不是素数则加入素数集 
		for(int j=1;prm[j]<=n/i;j++){//遍历所有素数 
			notp[i*prm[j]]=1;//标记合数 
			if(i%prm[j]==0) break;//保证合数均被最小质因子筛去 
		}
	}
}
