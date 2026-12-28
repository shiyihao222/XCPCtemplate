//=====并查集-种类并查集=====// 
int n,k;
int f[N],dis[N];//dis[]为距离祖节点的距离 
void init(){
	for(int i=1;i<=n;i++){
		dis[i]=0;
		f[i]=i;
	}
}
int find(int x){
	if(x==f[x]){
	    return f[x];
	}else{
		int u=find(f[x]);//新的祖节点
		dis[x] = (dis[x]+dis[f[x]])%3;//更新相对新祖节点的距离
		return f[x]=u;
	}
}
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin>>n>>k;
	init();
	int sum=0;
	while(k--){
		int t,x,y;
		cin>>t>>x>>y;
		if(x>n||y>n){//超出范围
			sum++;
			continue;
		}
		if(t==1){//同类操作
			if(find(x)==find(y)){//如果已经在一个集合
				if(dis[x]!=dis[y]){//如果距离不相等
					sum++;
				}
			}else{//否则合并集合
				int fx=find(x),fy=find(y);
				f[fx]=fy;
				dis[fx]=(dis[y]-dis[x]+3)%3;
			}
		}else{
			if(find(x)==find(y)){
				if((dis[x]+1)%3!=(dis[y])%3){
					sum++;
				}
			}else{
				int fx=find(x),fy=find(y);
				f[fx]=fy;
				dis[fx]=(dis[y]-dis[x]+3-1)%3;
			}
		}
	}
	cout<<sum;
	return 0;
 } 
