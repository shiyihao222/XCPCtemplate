//=====并查集=====// 
int n;
int f[N];//存储节点的祖节点
void init(){
	//初始化节点 
	for(int i=1;i<=n;i++){
		f[i]=i;
	}
} 
int find(int t){
	//查找并更新祖节点 
	if(t==f[t]) return t;
	else return f[t]=find(f[t]);
} 
int uni(int x,int y){
	//合并集合 
	int fx,fy;
	fx=find(x);
	fy=find(y);
	f[fx]=fy;
}
