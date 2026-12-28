#include<bits/stdc++.h>
using namespace std;
int n;
struct node{
	int l,r;
}a[100009];
bool cmp(node a,node b){
	return a.l<b.l;
}
int main()
{
	cin>>n;
	for(int i=1;i<=n;i++){
		cin>>a[i].l>>a[i].r;
	}
	int sum=0;
	sort(a+1,a+n+1,cmp);
	int min_a=-1e9-1;
	int ans=0;
	for(int i=1;i<=n;i++){
		if(a[i].l<=min_a){//如果当前点与上一个区间可共用一个点 
			min_a=min(min_a,a[i].r);
		}else{			//否则开新点 
			ans++;
			min_a=a[i].r;
		}
	}
	cout<<ans;
	return 0;
}
