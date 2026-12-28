#include<bits/stdc++.h>
using namespace std;
int n,m;
int ed[509][509];//邻接矩阵存储边
int dis[509];//1到i号点的距离
bool st[509];//当前点的最短路径是否已经确定
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin>>n>>m;
    memset(ed,0x3f,sizeof(ed));
    memset(dis,0x3f,sizeof(dis));
    while(m--){
        int u,v,w;
        cin>>u>>v>>w;
        ed[u][v]=min(ed[u][v],w);//重边只取最小值
    }
    dis[1]=0;//1号点到自己的距离为0
    for(int i=1;i<n;i++){//循环n-1遍确定n-1个点即结束 
        int idx=0;
        for(int j=1;j<=n;j++){//找到还未确定的点中路径最短的点
            if(!st[j]&&dis[j]<dis[idx]) idx=j;
        }
        if(idx==n) break;//如果确定n的最短路径则答案已找到 
        st[idx]=1;//确定该点最短路径 
        for(int j=1;j<=n;j++){
            dis[j]=min(dis[j],dis[idx]+ed[idx][j]);//更新最短距离
        }
    }
    if(dis[n]!=0x3f3f3f3f) cout<<dis[n];
    else cout<<-1;
    return 0;
}
