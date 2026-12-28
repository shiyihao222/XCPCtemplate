/*欧拉函数
求1-n之间与n互质的数的个数
n的质因数分解:N=p1^c1+p2^c2...pk^ck
phi[N]=N*(1-1/p1)*(1-1/p2)...*(1-1/pk)
即phi[N] = N * (p1-1)/p1 * (p2-1)/p2 ... * (pk-1)/pk
*/
//-----公式法求欧拉函数-----//
int phi(int n){
	int rel=n;
	for(int i=2;i<=n*i;i++){//质因数分解 
		if(n%i==0){//如果i是n的质因子 
			while(n%i==0) n/=i;//分解
			rel = rel/i*(i-1); //公式 
		}
	}
	if(n!=1) rel = rel/n*(n-1);//处理未分解完的质数 
	return rel;
}
//-----筛法求欧拉函数-----//
/*求从1-n所有数的欧拉函数的和
prm[j]是i的最小质因子 
phi[i]与phi[i*prm[j]]的质因子相同
phi[i]=i*(...)
phi[i*prm[j]]=i*prm[j]*(...)
prm[j]不是i的质因子 
phi[i]与phi[i*prm[j]]的质因子相差一个prm[j]
phi[i]=i*(...)
phi[i*prm[j]]=i*prm[j]*(...)*(1-1/prm[j])
*/ 
int prm[N],k;
bool notp[N];
int phi[N];
int get_phi(int n){
	notp[1]=1;
	phi[1]=1;
	for(int i=2;i<=n;i++){//素数筛 
		if(!notp[i]){//i是质数时 
			prm[++k]=i;//加入素数集 
			phi[i]=i-1;//素数的欧拉函数 
		}
		for(int j=1;prm[j]<=n/i;j++){
			 notp[i*prm[j]]=1;
			 if(i%prm[j]==0){//prm[j]是i的最小质因子 
			 	//phi[i]与phi[i*prm[j]]的质因子相同
				phi[i*prm[j]]=phi[i]*prm[j]; 
				break;
			 }else{//prm[j]不是i的质因子 
			 	//phi[i]与phi[i*prm[j]]的质因子相差一个prm[j]
			 	 phi[i*prm[j]]=phi[i]*(prm[j]-1);
			 }
		}
	}
	int rel=0;
	for(int i=1;i<=n;i++) rel+=phi[i];
	return rel;
}
