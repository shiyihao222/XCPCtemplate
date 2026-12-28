#include<bits/stdc++.h>
#define PII pair<int,int>
using namespace std;
int n,m;
int st[150009],dis[150009];//st表示该点是否已确定，1-i的最短路径 
vector<PII> ed[150009];//稀疏图 邻接表存点 
int main()
{
	ios::sync_with_stdio(false); 
	cin.tie(0);
	
	cin>>n>>m;
	for(int i=1;i<=m;i++){
		int x,y,w;cin>>x>>y>>w;
		ed[x].push_back({y,w});
	}
	memset(dis,0x3f,sizeof(dis));//给所有距离存为最大值 
	memset(st,0,sizeof(st)); 
	dis[1]=0;
	priority_queue<PII,vector<PII>,greater<PII>> heap;//小根堆存储当前已更新的点及其距离1的距离 
	heap.push({0,1});//PII 第一个值为距离 第二个为点 
	while(heap.size()){
		PII t=heap.top();//小根堆堆顶即为距离最小的点 
		heap.pop();
		int val=t.second,dist=t.first;
		if(st[val]) continue;//如果已经确定则跳过
		st[val]=1;//确定当前点 
		if(val==n) break;//如果遍历到n则已找到答案 
		for(auto pii:ed[val]){//遍历当前点的所有边 更新答案 
			int y=pii.first,w=pii.second; 
			if(dis[y]>dist+w){//如果当前点有更优路径 
				dis[y]=dist+w;
				heap.push({dis[y],y});
			}
		}
	} 
	if(dis[n]==0x3f3f3f3f) cout<<"-1";//如果dis[n]未更新则不存在路径 
	else cout<<dis[n];
	return 0;
}
