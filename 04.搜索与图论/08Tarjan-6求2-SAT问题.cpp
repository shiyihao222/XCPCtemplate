/*370. 卡图难题
2-SAT问题
存在N个变量,每个变量有2种取值,并给定M对约束条件
先将取值转化为节点i表示i取值为0,i+n表示i取值为1
约束条件转化为边 如果a成立 则推出b一定成立
则按照约束关系转化为图
tarjan求scc后scc内关系可以互相推导,
某一个值确定,则scc中的值都确定
则若scc中同时存在i和i+n则矛盾

a&b = 0 时: 
(a=1 => b=0) => 建边 (a+n->b)
(b=1 => a=0)  建边(b+n->a) 
a&b = 1时:
a,b必然等于1 所以如果有scc包含a=0则一定矛盾
所以 建边(a,a+n) 同理 建边(b,b+n)
a|b = 0时:
a,b必然为0同理 a&b = 1
(a+n->a) (b+n,b) 
a|b = 1时:
(a=0 => b=1) => (a->b+n)
(b=0 => a=1) => (b->a+n)
a^b = 0时:
(a->b) (a+n,b+n)
a^b = 1时:
(a,b+n) (a+n,b) (b,a+n) (b+n,a)
*/
#include<bits/stdc++.h>
#define PII pair<int,int>
#define fi first
#define se second
#define pb push_back
#define bg begin
#define ed end
#define INF 0x3f3f3f3f
#define N 1009
#undef x1
#undef x2
#undef y1
#undef y2
#define int long long 
using namespace std;
int n,m;
vector<int> e[2*N];
int dfn[2*N],low[2*N];
int dfnIdx;
int sccIdx;
int belong[2*N];
stack<int> s;
void tarjan(int u){
	dfn[u]=low[u]=++dfnIdx;
	s.push(u);
	for(auto v:e[u]){
		if(dfn[v]==0){
			tarjan(v);
			low[u]=min(low[u],low[v]);
		}else if(belong[v]==0){
			low[u]=min(low[u],dfn[v]);
		}
	}
	if(dfn[u]==low[u]){
		++sccIdx;
		while(s.top()!=u){
			belong[s.top()]=sccIdx;
			s.pop();
		}
		belong[s.top()]=sccIdx;
		s.pop();
	}
}
void sol() {
	cin>>n>>m;
	for(int i=1;i<=m;i++){
		int a,b,c;
		string s;
		cin>>a>>b>>c>>s;
		if(s=="AND"){
			if(c==0){
				e[a+n].pb(b);
				e[b+n].pb(a);
			}else{
				//a,b必须为1即若a为0则不成立
				e[a].pb(a+n);
				e[b].pb(b+n); 
			}
		}else if(s=="OR"){
			if(c==0){
				//a,b必须为0
				e[a+n].pb(a);
				e[b+n].pb(b); 
			}else{
				e[a].pb(b+n);
				e[b].pb(a+n);
			}
		}else{
			if(c==0){
				e[a].pb(b);
				e[b].pb(a);
				e[a+n].pb(b+n);
				e[b+n].pb(a+n);
			}else{
				e[a].pb(b+n);
				e[a+n].pb(b);
				e[b].pb(a+n);
				e[b+n].pb(a);
			}
		}
	}
	for(int i=1;i<=2*n;i++){
		if(dfn[i]==0) tarjan(i);
	}
	for(int i=1;i<=n;i++){
//		cout<<i<<" "<<belong[i]<<" "<<belong[i+n]<<'\n';
		if(belong[i]==belong[i+n]){
			cout<<"NO";
			return ;
		}
	}
	cout<<"YES";
}
signed main() {
//	ios::sync_with_stdio(false);
//	cin.tie(0);
	sol();
	return 0;
}
/*
4 4
0 1 1 AND
1 2 1 OR
3 2 0 AND
3 0 0 XOR
*/
