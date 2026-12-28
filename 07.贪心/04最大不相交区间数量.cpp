#include<bits/stdc++.h>
#define N 100009
using namespace std;
struct node{
	int l,r;
}a[N];
int n;
bool cmp(node a,node b){
	return a.l<b.l;
}
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin>>n;
	for(int i=1;i<=n;i++){
		cin>>a[i].l>>a[i].r;
	}
	sort(a+1,a+n+1,cmp);
	int min_r=a[1].r;
	int ans=1;
	for(int i=1;i<=n;i++){
		if(a[i].l<=min_r){
			min_r=min(min_r,a[i].r);
		}else{
			ans++;
			min_r=a[i].r;
		}
	}
	cout<<ans;
	return 0;
}
