#include<bits/stdc++.h>
using namespace std;
//求[l,r]区间内所有数字相与 
int sol(int l,int r){
	while(l<r){
		r-= r & -r;
	} 
	return r;
}
/*位运算优化搜索：
出现需要标记<=63个的可行解时 考虑使用二进制掩码
1.置1操作
mask |= (1<<(idx-1)) ;
2.置0操作
mask &= ~(1<<(idx-1)) ; 
3.获取掩码中1的个数
__builtin_popcount(mask) ;
4.遍历掩码中的1
while(avi){
	//获取最低位的位次 
	int idx=__builtin_ctz(avi);
	
	avi-=lowbit(avi);
}
*/ 
signed main()
{ 
	int x=1;
	//要求参数不能为0
	if(x==0) return 0;
	//统计x末尾0的个数--即lowbit是第几位1 
	cout<<__builtin_ctz(x)<<'\n';
	//统计所有1的个数 
	cout<<__builtin_popcount(x);
	return 0;
 } 
