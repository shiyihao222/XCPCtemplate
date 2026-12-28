/*二分图匹配
1.选择左部节点和右部节点并保证其中没有边
2.确定建边的意义
3.match为未遍历集合所匹配的点
4.保证只遍历一个集合
5.每次初始化st*/
#include<bits/stdc++.h> 
#define N 100009
using namespace std;
int n1,n2,m;
int h[N],e[N],ne[N],idx;
int match[N];//表示右部节点中当前匹配的点
bool st[N];//右部节点中的点是否已经尝试匹配新的点
void add(int a,int b){
	e[++idx]=b;
	ne[idx]=h[a];
	h[a]=idx;
}
bool find(int t){
	for(int i=h[t];~i;i=ne[i]){
		int j=e[i];
		//在此检查当前的匹配是否合法避免不合法的点更改st和match
		if(!st[j]){//如果当前点未遍历 
			st[j]=true; 
			if(match[j]==0||find(match[j])){//如果当前点未匹配或匹配点有其他点可匹配 
				match[j]=t;//让t匹配该点 
				return true;
			}
		}
	}
	return false;
} 
int sol(){
	cin>>n1>>n2>>m;
	for(int i=1;i<=m;i++){
		int u,v;
		cin>>u>>v;
		add(u,v);
	}
	int rel=0;//只遍历第一个集合中的点
	for(int i=1;i<=n1;i++){
		memset(st,0,sizeof st);//重置已经遍历的点
		if(find(i)) rel++;//如果匹配成功 
	} 
	cout<<rel;
}