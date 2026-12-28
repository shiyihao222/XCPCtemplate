/*快速幂
对于求a^k mod p 实现logk解法
将k分解为2的幂相加
11 = 2^3 + 2^1 + 2^0 
11 = 1011B 
a^11 = a^2^3 * a^2^1 * a^2^0 
仅需对k二进制分解
*/
//-----快速幂-----// 
int q_pow(int a,int k,int p){
	int rel=1%p;a%=p;
	while(k){
		if(k&1) rel=rel*a%p;
		k>>=1;
		a=a*a%p;
	}
	return rel;
}
//-----64位整数相乘-----//
/*a,b,p<=10^18 求a*b%p
考虑将乘数b二进制分解
即a + a^2 + a^4 +...
*/
int qpow(int a,int b,int p){
	int rel=0%p;a%=p;
	while(b){
		if(b&1) rel=(rel+a)%p;
		b>>=1;
		a=(a+a)%p;//a*2
	}
	return rel%p;
}
//-----快速幂求逆元-----//
/*逆元	a*x ≡ 1 (mod m)，则称 x 为 a 的模逆元
费马小定理 a^(p-1) ≡ 1 (mod p)
a与p互质时才存在逆元 
*/ 
void get(int a,int p){
	if(a%p!=0){
		cout<<q_pow(a,p-2,p)<<'\n';
	}else{
		cout<<"impossible\n"
	}
} 
