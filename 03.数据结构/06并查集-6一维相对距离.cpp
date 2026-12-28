//=====并查集-一维相对距离模型=====// 
#include<bits/stdc++.h>
#define int long long 
#define N 200009
using namespace std;
int n,m,q;
int f[N],d[N];
int find(int t){
	if(t==f[t]) return t;
	else{
		int ft=find(f[t]);
		d[t]+=d[f[t]];
		return f[t]=ft;
	}
}
int uni(int x,int y,int v){
	int fx=find(x);
	int fy=find(y);
	d[fx]=d[y]-d[x]+v;
	f[fx]=fy;
	return true;
}
void sol(){
	for(int i=1;i<=100000;i++){
		f[i]=i;
		d[i]=0;
	}
	cin>>n>>m>>q;
	for(int i=1;i<=m;i++){
		int l,r,s;
		cin>>l>>r>>s;
		uni(l-1,r,s);
	}
	while(q--){
		int l,r;
		cin>>l>>r;
		if(find(l-1)==find(r)){
			cout<<d[l-1]-d[r]<<'\n';
		}else{
			cout<<"UNKNOWN\n";
		}
	}
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	sol();
	return 0;
 } 
