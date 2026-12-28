/*割点 
定义:删去割点后图的连通分量增加
如果low[v]>=dfn[u]
下方的点不能回到u上方的点
则删去u后上方的连通分量于下分将不再连通 
则u是割点 
例外:当u 为根节点时u上方没有连通分量
此时考虑u有几个独立子树,若大于等于2个
则删去u后这两个独立子树将不再连通 
*/
int n,m;
vector<PII> e[N];
int dfn[N],low[N];
int dfnIdx;
stack<int> s;
vector<int> ans;
void tarjan(int u,int pree){
	dfn[u]=low[u]=++dfnIdx;
	s.push(u);
	int son=0; 
	for(int i=0;i<e[u].size();i++){
		int v=e[u][i].se;
		if(e[u][i].fi==pree) continue;
		if(dfn[v]==0){//树边 
			son++;
			tarjan(v,e[u][i].fi);
			low[u]=min(low[u],low[v]);
			if(low[v]>=dfn[u]){
				//不是根节点 或 有两个及以上的独立子树 
				if(pree!=0||son>=2){
					ans.pb(u);
				}
			}
		}else {//回边 
			low[u]=min(low[u],dfn[v]);
		}
	}
}
void sol() {
	cin>>n>>m;
	for(int i=1;i<=m;i++){
		int u,v;
		cin>>u>>v;
		if(u==v) continue;
		e[u].pb({i,v});
		e[v].pb({i,u});
	}
	for(int i=1;i<=n;i++){
		if(dfn[i]==0) tarjan(i,0);
	}
	sort(ans.begin(),ans.end()); 
	ans.erase(unique(ans.begin(),ans.end()),ans.end()); 
	cout<<ans.size()<<'\n';
	for(int i=0;i<ans.size();i++){
		cout<<ans[i]<<" ";
	}
}
/*
6 7
1 2
1 3
1 4
2 5
3 5
4 5
5 6

1
5
*/
//=====Tarjan删去一个点后最大连通块数量=====// 
int rel=0;//rel为删除点后的最大增量 
void tarjan(int u,int pree){
	dfn[u]=low[u]=++dfnIdx;
	int son=0,cnt=0;
	for(int i=0;i<e[u].size();i++){
		int v=e[u][i].se;
		if(e[u][i].fi==pree) continue;
		if(dfn[v]==0){//树边 
			son++;
			tarjan(v,e[u][i].fi);
			low[u]=min(low[u],low[v]);
			if(low[v]>=dfn[u]){
				//不是根节点 或 有两个及以上的独立子树 
				if(pree!=0||son>=2){
					cnt++;
				}
			}
		}else {//回边 
			low[u]=min(low[u],dfn[v]);
		}
	}
	if(pree==0) rel=max(rel,son-1);
	else rel=max(rel,cnt);
}
void sol() {
	while(1){
		cin>>n>>m;
		if(n==0&&m==0) break;
		dfnIdx=0;
		memset(dfn,0,sizeof(dfn));
		memset(low,0,sizeof(low));
		ans=0;
		rel=0;
		for(int i=0;i<n;i++){
			e[i].clear();
		}
		if(m==0){
			cout<<n-1<<'\n';
			continue;
		}
		for(int i=1;i<=m;i++){
			int u,v;
			cin>>u>>v;
			if(u==v) continue;
			e[u].pb({i,v});
			e[v].pb({i,u});
		}
		for(int i=0;i<n;i++){
			if(dfn[i]==0){
				tarjan(i,0);
				ans++;
			}
		}
		cout<<ans+rel<<'\n';
	}
}
//=====Tarjan算法求删除点后a，b是否连通=====//
/*求使其不连通删去点的最小编号 
1. 一定是割点 low[v]>=dnf[u]
2.  b一定在v的子树内 dfn[v]<=dfn[b] */
void tarjan(int u,int pree){
	dfn[u]=low[u]=++dfnIdx;
	for(int i=0;i<e[u].size();i++){
		int v=e[u][i].se;
		if(e[u][i].fi==pree) continue;
		if(dfn[v]==0){//树边 
			tarjan(v,e[u][i].fi);
			low[u]=min(low[u],low[v]); 
//			cout<<u<<" "<<v<<" "<<low[v]<<" "<<dfn[u]<<'\n';
			if(low[v]>=dfn[u]&&u!=a&&dfn[v]<=dfn[b]){
				ans.pb(u);
			}
		}else{//回边  
			low[u]=min(low[u],dfn[v]);
		}
	}
}
/*删去某节点的边后，x,y不连通的有序点对数量
考虑使用割点定义，删去点后连通块数量增加
对于不是割点的节点 abs=n-1
对于割点，
1.考虑将v所在子树的节点放在x上，其余放在y上有
rel+= _size[v]*(n-size[v]) 
2.考虑将pre上方所有点放在x上，其余放在y上
3.考虑将u放在x上，其余放在y上
注意：满足low[v]>=dnf[u]先计算再考虑是否为割点
根节点当son<2时会漏加 一个 
*/ 
int n,m;
int dfn[N],low[N];
int dfnIdx;
int _size[N];//表示i为子树的节点数量 
vector<PII> e[N];
int ans[N];
void tarjan(int u,int pree){
	int rel=0;//记录当前节点删去后能产生的点对数量 
	dfn[u]=low[u]=++dfnIdx;
	int son=0;
	int sum=0;//当删去u节点后，除u的父节点的连通块，还剩多少节点 
	for(int i=0;i<e[u].size();i++){
		int v=e[u][i].se;
		if(pree==e[u][i].fi) continue;
		if(dfn[v]==0){//树边 
			son++;//树边子树 
			tarjan(v,e[u][i].fi);
			low[u]=min(low[u],low[v]);
			_size[u]+=_size[v];//更新当前节点的大小 
//			cout<<u<<" "<<v<<" "<<low[v]<<" "<<dfn[u]<<'\n';
			if(low[v]>=dfn[u]){
				sum+=_size[v];//计算删去u后不能与上方连通的数量 
				rel+=_size[v]*(n-_size[v]);
			}
		}else{
			low[u]=min(low[u],dfn[v]);
		}
	}
	if(pree==0&&son<=1){//如果不是割点 
		ans[u]=2*(n-1);
	}else{//是割点
		//把u上方的点放在x上，u和子树放在y上 + 把u放在x上 
		rel+=(n-sum-1)*(sum+1) + n-1;
		ans[u]=rel;
	}
}
void sol() {
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		_size[i]=1;
	}
	for(int i=1;i<=m;i++){
		int u,v;
		cin>>u>>v;
		e[u].pb({i,v});
		e[v].pb({i,u});
	}
	tarjan(1,0);
	for(int i=1;i<=n;i++){
		cout<<ans[i]<<"\n";
	}
}
