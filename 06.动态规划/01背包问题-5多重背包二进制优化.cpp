#include<bits/stdc++.h>
#define N 2009
using namespace std;
int n,m;
int v[N],w[N],s[N];
int dp[N];
int main()
{
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		cin>>v[i]>>w[i]>>s[i];
		int rest=s[i];
		for(int k=1;rest!=0;k<<=1){
			int cnt=min(k,rest);
			int vv=cnt*v[i];
			int ww=cnt*w[i];
			for(int j=m;j>=0;j--){
				dp[j]=max(dp[j],dp[j-vv]+ww);
			}
			rest-=k;
		}
	}
	cout<<dp[m];
	return 0;
}
