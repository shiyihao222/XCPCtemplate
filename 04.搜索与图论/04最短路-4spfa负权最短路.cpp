#include <bits/stdc++.h>
using namespace std;
const int N=100009;
int n,m;
int h[N],e[N],ne[N],w[N],idx=0;
int dis[N],st[N];
void push(int a,int b,int c){
	e[++idx]=b;
	w[idx]=c;
	ne[idx]=h[a];
	h[a]=idx;
}、 
void spfa(){ 
	memset(dis,0x3f,sizeof(dis));dis[1]=0;
	queue<int> q;
	q.push(1);
	st[1]=true;
	while(q.size()){
		int t=q.front();
		q.pop();
		st[t]=false;
		for(int i=h[t];i;i=ne[i]){//遍历当前点的所有边 
			int j=e[i];
			if(dis[j]>dis[t]+w[i]){//如果有最优路径 
				dis[j]=dis[t]+w[i];//更新最优路径 并加入队列 
				if(!st[j]){//如果该点没有加入队列中 
					q.push(j);//加入队列
					st[j]=true;//更新为已在队列
				}
			}
		}
	}
	if(dis[n]==0x3f3f3f3f) cout<<"impossible";
	else cout<<dis[n];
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
