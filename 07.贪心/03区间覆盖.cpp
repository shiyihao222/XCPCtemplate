#include<bits/stdc++.h>
#define N 100009
using namespace std;
int n,s,t;
struct node{
	int l,r;
}a[N];
bool cmp(node a,node b){
	return a.l<b.l;
}
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin>>s>>t;
	cin>>n;
	for(int i=1;i<=n;i++){
		cin>>a[i].l>>a[i].r;
	}
	sort(a+1,a+n+1,cmp);
	int max_r=s;
	int idx=s;
	int ans=1;
	for(int i=1;i<=n;i++){
		if(a[i].l<=idx){
			//选取l小于idx的最大的r 
			max_r=max(max_r,a[i].r);
		}else if(a[i].l<=max_r){
			//如果能连上 - 更新答案和idx 
			max_r=max(max_r,a[i].r);
			ans++;
		}else{
			//如果连不上就不存在答案 
			cout<<-1;
			return 0;
		}
		if(max_r>=t){
			//找到答案输出 
			cout<<ans;
			return 0;
		}
	}
	//未找到答案 
	cout<<-1;
	return 0;
 } 
