#include<bots/stdc++.h>
using namespace std;
int n;
//当k=2时
int sol(int n){
	int m=1;//当n等于2的幂时1号位能存活 
	while(m<=n) m*=2;	//在杀n-m个人后只剩下m个人 
	m/=2;				//此时动手的人为1号位 
	return 2*(n-m)+1;
} 
//线性算法 
int sol_1(int n,int k){
	int rel=0;
	for(int i=1;i<=n;++i) rel = (rel+k)%i;//基于递推式j(i)=(j(i-1)+k) mod i 
	return rel;
} 
//对数算法 
int josephus(int n, int k) {
	if (n == 1) return 0;
 	if (k == 1) return n - 1;
  	if (k > n) return (josephus(n - 1, k) + k) % n;  // 线性算法
  	int res = josephus(n - n / k, k);
  	res -= n % k;
  	if (res < 0)
    	res += n;  // mod n
  	else
    	res += res / (k - 1);  // 还原位置
  	return res;
}
int main()
{
	cin>>n;
	cout<<josephus(n,2)+1;
	return 0;
}
