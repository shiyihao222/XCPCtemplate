#include<bits/stdc++.h>
#define N 200009
using namespace std;
int flg[N+1]; //记录每一轮步数 
int flg1[N+1];//记录是否已遍历 
int a[N];
int ans=1000000;
void dfs(int e,int t) {
	if(flg[e]){
		ans=min(ans,t-flg[e]);
		return;
	}else if(!flg[e]&&flg1[e]){
		return;
	}else{
		flg[e]=t;
		flg1[e]=t;
		dfs(a[e],t+1);
	}
}
int main() {
	int n;
	scanf("%d",&n);
	for(int i=1; i<=n; i++) {
		int t;
		scanf("%d",&t);
		a[i]=t;
	}
	for(int i=1; i<=n; i++) {
		if(!flg1[i]){
			memset(flg,0,sizeof(flg));
			dfs(i,1);
		}
	}
	cout<<endl;
	printf("%d\n",ans);
	return 0;
}
