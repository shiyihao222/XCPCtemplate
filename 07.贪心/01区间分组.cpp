#include<bits/stdc++.h>
#define N 100009
using namespace  std;
struct node{
	int a,b;
}a[N];
int n;
priority_queue<int,vector<int>,greater<int>> q;//每个组内最大的r；q.top()为最小可放的r 
bool cmp(node a,node b){
	return a.a<b.a;
}
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin>>n;
	for(int i=1;i<=n;++i){
		cin>>a[i].a>>a[i].b;
	}
	sort(a+1,a+n+1,cmp);
	q.push(a[1].b);
	int ans=1;
	for(int i=2;i<=n;++i){
		if(a[i].a>q.top()){//如果可以放入就更新 
			q.pop();
			q.push(a[i].b);
		}else{			//否则开新组 
			ans++;
			q.push(a[i].b);
		}
	}
	cout<<ans;
	return 0;
}
