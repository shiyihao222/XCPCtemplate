#include<bits/stdc++.h>
using namespace std;
int main()
{
	//快读
	ios::sync_with_stdio(false);
	cin.tie(nullptr); 
	//string 转 整数
	stoi()//int
	stol()//long
	stoll()//long long 
	isdigit();//是否为数字 
	isupper();//是否为大写字母 
	islower();//小写 
	**__builtin_popcount(i):** //求 i 的二进制中 1 的个数 
	round(double x):  //四舍五入 
	ceil(double x):  //向上取整 
	floor(double x):  //向下取整 
	**__gcd(int a, int b): ** //内置 gcd 
	//二分 
	Lower_bound(a, a + n, t) //返回a中第一个大于等于t的数的下标 
	upper_bound(a, a+n , t)  //返回a中第一个大于t的数的下标 
	//全排列 
	next_permutation(tmp + 1, tmp + 6): //数组进行全排列
	/*使用前需要排序且要使用dowhile防止漏操作 
	sort(a+1,a+n+1);
	do{
	}while(next_permutation(a+1,a+n+1)); 
	*/ 
	//去重
	a.sort(a.begin(),a.end());
	a.erase(unique(a.begin(),a.end()),a.end()); 
	#define setPrec(n) cout << fixed << setpricision(n) 设置小数点后 n 位输出 
	//排序
	int a[N+1];
	sort(a+1,a+n+1);//默认从小到大排序
	vector<int> a;
	sort(a.begin(),a.end());
	//自定义排序
	bool cmp(int a,int b){
		return a>b;
	} 
	sort(a+1,a+n+1,cmp);
	//lambda
	sort(a+1,a+n+1,[](int a,int b){
		return a>b;
	}) ;
	//重载运算符
	struct node{
		int l,r;
		bool operator<(const node &a)const{
			if(l!=a.l) return l<a.l;
			else return r<a.r;
		}
	}; 
}

