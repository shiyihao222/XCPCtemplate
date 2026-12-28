/*371. 牧师约翰最忙碌的一天
还是考虑如何构造关系
必须满足互斥
当a取sta状态 与b取stb状态重合时
则 建边
(a+sta*n,b+(stb^1)*n)
(b+stb*n,a+(sta^1)*n) 
最后根据tarjan算法符合倒序拓扑序
选则scc编号小的来赋值
选汇点，不会导致矛盾 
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
using namespace std;
int n;
struct node{
	int l,r,d;
}qur[N];
vector<int> e[2*N];//2-sat关系图
//tarjan 
int dfn[2*N],low[2*N];
int dfnIdx; 
int sccIdx;
vector<int> sccarr[2*N];
int belong[2*N];//记录所属的scc 
stack<int> s;
//获取对应分钟 
int get(string s){
	int h=0,m=0;
	h+=s[0]-'0';
	h*=10;
	h+=s[1]-'0';
	m+=s[3]-'0';
	m*=10;
	m+=s[4]-'0';
	return h*60+m;
} 
//检查是否重叠 
bool check(node a,int sta,node b,int stb){
	int l1,r1,l2,r2;
	if(sta==0){
		l1=a.l;r1=a.l+a.d;
	}else{
		l1=a.r-a.d;r1=a.r;
	}
	if(stb==0){
		l2=b.l;r2=b.l+b.d;
	}else{
		l2=b.r-b.d;r2=b.r;
	}
	if(l1<l2&&l2<r1||l1<r2&&r2<r1||l2<=l1&&r1<=r2) return 1;
	else return 0;
}
void tarjan(int u){
	dfn[u]=low[u]=++dfnIdx;
	s.push(u);
	for(auto v:e[u]){
		if(dfn[v]==0){//树边 
			tarjan(v);
			low[u]=min(low[u],low[v]);
		}else if(belong[v]==0){//回边 
			low[u]=min(low[u],dfn[v]);
		}
	}
	if(dfn[u]==low[u]){//scc 
		++sccIdx;
		while(s.top()!=u){
			sccarr[sccIdx].pb(s.top());
			belong[s.top()]=sccIdx;
			s.pop();
		}
		sccarr[sccIdx].pb(s.top());
		belong[s.top()]=sccIdx;
		s.pop();
	}
}
int flg[N];//标记哪个变量已赋值 
string put(int t){//分钟转24小时 
	string rel="00:00";
	int h=t/60;
	rel[0]=h/10+'0';
	rel[1]=h%10+'0';
	int m=t%60;
	rel[3]=m/10+'0';
	rel[4]=m%10+'0';
	return rel;
}
void sol() {
	cin>>n;
	for(int i=1;i<=n;i++){
		string s1,s2;int d;
		cin>>s1>>s2>>d;
		qur[i]={get(s1),get(s2),d};
	}
	//2-sat建图 
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			if(check(qur[i],0,qur[j],0)){
				e[i].pb(j+n);
				e[j].pb(i+n);
			}
			if(check(qur[i],1,qur[j],0)){
				e[i+n].pb(j+n);
				e[j].pb(i);
			}
			if(check(qur[i],0,qur[j],1)){
				e[i].pb(j);
				e[j+n].pb(i+n);
			}
			if(check(qur[i],1,qur[j],1)){
				e[i+n].pb(j);
				e[j+n].pb(i);
			}
		}
	}
	for(int i=1;i<=2*n;i++){
		if(dfn[i]==0) tarjan(i);
	}
	//检查冲突 
	for(int i=1;i<=n;i++){
//		cout<<belong[i]<<" "<<belong[i+n]<<'\n';
		if(belong[i]==belong[i+n]) {
			cout<<"NO";
			return ;
		}
	}
	memset(flg,-1,sizeof(flg));
	for(int i=1;i<=2*n;i++){
		//选择编号小的来赋值 
		if(i<=n){
			if(belong[i]<belong[i+n]){
				flg[i]=0;
			}else{
				flg[i]=1;
			}
		} else{
			if(belong[i-n]<belong[i]){
				flg[i-n]=0;
			}else{
				flg[i-n]=1;
			}
		}
	}
	cout<<"YES\n";
	for(int i=1;i<=n;i++){
		int l,r;
		if(flg[i]==0){
			l=qur[i].l;
			r=qur[i].l+qur[i].d;
		}else{
			l=qur[i].r-qur[i].d;
			r=qur[i].r;
		}
//		cout<<flg[i]<<" "<<qur[i].l<<" "<<qur[i].r<<" ";
//		cout<<l<<" "<<r<<'\n';
		cout<<put(l)<<" "<<put(r)<<'\n';
	}
}
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(0);
	sol();
	return 0;
}
/*
2
08:00 09:00 30
08:15 09:00 20
*/
