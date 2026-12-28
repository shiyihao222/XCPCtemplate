#include<bits/stdc++.h>
using namespace std;
const int N = 100009;
int n,m;
int h[N],e[N],w[N],ne[N],idx;
int dis[N],st[N],cnt[N];//cnt[i]为当前该点到1的最短路径经过了几条边 
void push(int a,int b,int c){
	e[++idx]=b;
	w[idx]=c;
	ne[idx]=h[a];
	h[a]=idx;
}
void spfa(){//判断是否存在负环 
	memset(dis,0x3f3f3f3f,sizeof(dis));
	memset(cnt,0,sizeof(cnt));
	dis[1]=0;
	queue<int> q;
	for(int i=1;i<=n;++i){//加入所有点	防止负环无法从1到达 
		q.push(i);
		st[i]=true;
	}
	while(q.size()){
		int t=q.front();
		q.pop();
		st[t]=false;
		for(int i=h[t];i;i=ne[i]){
			int j=e[i];
			if(dis[j]>dis[t]+w[i]){
				dis[j]=dis[t]+w[i];
				cnt[j]=cnt[t]+1;//更新为从t再经过一条边到达 
				if(cnt[j]>=n){//如果存在经过边为n则存在负环 
					cout<<"Yes";
					return ;
				} 
				if(!st[j]){
					q.push(j);
					st[j]=true;
				}
			}
		}
	}
	cout<<"No";
}
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	
	cin>>n>>m;
	for(int i=1;i<=m;i++){
		int x,y,z;cin>>x>>y>>z;
		push(x,y,z);
	}
	spfa();
	return 0;
}
