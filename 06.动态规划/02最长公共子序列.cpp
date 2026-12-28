//-----最长公共子序列(LCS)-----//
//O(N^2) 
/*先考虑暴力递归 
a中前i个与b中前j个的最长公共子序列长度 
对于f(i,j)有四种情况 
1.当前a[i]==a[j] 则f(i,j)=f(i-1)(j-1)+1;
否则 
2.a[i-1]==b[j] f(i,j)=f(i-1)(j)
3.a[i]==b[j-1] f(i,j)=f(i)(j-1)
4.f(i,j)=f(i-1)(j-1)
而2,3包含4所以有 
if(a[i]==b[j]) f[i][j]=f[i-1][j-1]+1;
else f[i][j]=max(f[i-1][j],f[i][j-1]);
*/
int a[1009],b[1009];
int f[1009][1009];
void sol(){
	int ans=0;
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			if(a[i]==b[j]){
				//如果该位置相等则更新最大长度 
				f[i][j]=f[i-1][j-1]+1;
			}else{
				//否则当前位置不能更新答案
				//取之前的元素的最大值 
				f[i][j]=max(f[i-1][j],f[i][j-1]);
			}
			ans=max(ans,f[i][j]);
		}
	}
	cout<<ans;
}
