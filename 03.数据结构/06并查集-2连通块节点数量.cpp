//=====连通块节点数量=====// 
int n,m;
int f[N],sum[N];//f[x]为x的祖节点	sum[x]为以x为祖节点的连通块节点的数量 
void init(){//初始化
    for(int i=1;i<=n;i++){
        f[i]=i;
        sum[i]=1;
    }
}
int find(int x){
    if(x==f[x]) return x;
    else return f[x]=find(f[x]);
}
void uni(int x,int y){
    x=find(x);
    y=find(y);
    f[x]=y;
    if(x!=y) sum[y]+=sum[x];//如果两个点不在同一个连通块内则合并其数量 
}
