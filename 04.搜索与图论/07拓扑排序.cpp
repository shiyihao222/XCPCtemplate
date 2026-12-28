#include<bits/stdc++.h>
using namespace std;
const int N = 100009;
int n,m;
vector<int> ed[N];
queue<int> q; 
int flg[N],l[N],r[N];//l为当前点的入度，r为出度 
vector<int> ans;
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin>>n>>m;
	for(int i=1;i<=m;i++){
		int u,v;
		cin>>u>>v;
		ed[u].push_back(v);
		r[u]++;//出度 
		l[v]++;//入度 
	}
	for(int i=1;i<=n;i++){
		if(l[i]==0){//加入所有入度为0的点 
			q.push(i);
		}
	}
	while(!q.empty()){
		int t=q.front();
		q.pop(); 
		ans.push_back(t);//加入答案 
		for(int num:ed[t]){
			l[num]--;
			if(l[num]==0){//如果入度为0,就加入队列 
				q.push(num);
			}
		}
	}
	if(ans.size()==n){//如果所有点都被加入则不存在环 
		for(int num:ans){
			cout<<num<<' ';
		}
	}else{//否则存在环 
		cout<<"-1";
	}
	return 0;
}
