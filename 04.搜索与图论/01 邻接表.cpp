const int N 100009; 
int h[N],e[N],ne[N],idx;
//h[节点]=下标  h[i]为节点i指向的下标
//e[下标]=节点	e[idx]为下标为idx的点 
//ne[下标]=下标 ne[idx]为下标idx指向的下标 
void add(int a,int b){
	e[++idx]=b;
	ne[idx]=h[a];
	h[a]=idx;
}
struct G{
	//to[边的序号]=节点 该边指向的节点
	//nxt[边的序号]=边的序号 该边的下一条边的序号
	//head[节点]=边的序号 该节点的第一条边的序号
	int to[M],nxt[M],w[M];
	int head[N],cnt;
	void init(){
		memset(head,0,sizeof(head));
		cnt=1;
	}
	void add(int u,int v){
		to[++cnt]=v;
		nxt[cnt]=head[u];
		//w[cnt]=w_;
		head[u]=cnt;
	}
	#define forE(i,u) for(int i=head[u];i;i=nxt[i])
};
