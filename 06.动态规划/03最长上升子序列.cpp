//------最长上升子序列(LIS)-----//
//洛谷 B3637(模板题)
//洛谷 P2782(前50测试点) 
//洛谷 P1020 
//DP做法 复杂度(n^2) 
const int N = 5009;
int a[N];
int f[N];//表示以当前点结尾的最长上升子序列的长度 
int rel=0;
for(int i=1;i<=n;i++){
	f[i]=1;
	for(int j=1;j<i;j++){
		//寻找最优的子序列将i加入其中 
		if(a[j]<a[i]) f[i]=max(f[i],f[j]+1); 
	}
	//更新最优答案 
	rel=max(rel,f[i]);
}
