#include<bits/stdc++.h>
using namespace std;
const int N= 100009;
int n,m;
vector<int> ed[N];
struct node{
	int num,cnt;
};
int flg[N];
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin>>n>>m;
	for(int i=1;i<=m;i++){
		int u,v;cin>>u>>v;
		ed[u].push_back(v);
	}
	queue<node> q;
	q.push({1,0});
	while(!q.empty()){
		node t=q.front();
		flg[t.num]=1;
		q.pop();
		if(t.num==n){
			cout<<t.cnt;
			return 0;
		}
		for(int num:ed[t.num]){
			if(flg[num]==0) q.push({num,t.cnt+1});
		}
	}
	cout<<"-1";
	return 0;
}
