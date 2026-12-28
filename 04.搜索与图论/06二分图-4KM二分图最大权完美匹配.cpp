/*最大权O(n^4)
n<=100 
利用定标先考虑最优答案
匹配失败时考虑在保证之前答案前提下
降低要求 再次尝试匹配 
*/ 
#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
#define int long long 
using namespace std;
const int N=509;
int n,m;
int w[N][N];
//=====二分图=====// 
int match[N];
int ast[N],bst[N];//记录是否访问过 
//=====km=====//
int la[N],lb[N];//顶标 
int slack[N];//右部点匹配的节点中 la[u]+lb[v]-w[u][v]最小值 
bool find(int u){
	ast[u]=1;
	//遍历所有的右部点 
	for(int v=1;v<=n;v++){
		if(!bst[v]){
			int dta=la[u]+lb[v]-w[u][v];
			if(dta==0) {//如果满足就匹配 
				bst[v]=1;
				if(!match[v]||find(match[v])){
					match[v]=u;
					return 1;
				}
			}else{//否则更新slack 尝试下个点 
				slack[v]=min(slack[v],dta);
			}
		}
	}
	return 0;
}
void km(){
	memset(match,0,sizeof(match));
	//初始化顶标 
	for(int i=1;i<=n;i++){
		la[i]=-0x3f3f3f3f;
		lb[i]=0;
		for(int j=1;j<=n;j++){
			la[i]=max(la[i],w[i][j]);
		}
	}
	for(int i=1;i<=n;i++){
	 	while(true){
	 		memset(ast,0,sizeof(ast));
	 		memset(bst,0,sizeof(bst));
	 		fill(slack+1,slack+n+1,INF);
	 		if(find(i)) break;//如果能成功匹配就下一个
			//否则更新顶标
			int dta=INF;//寻找当前更新的最小量 
			for(int i=1;i<=n;i++){
				dta=min(dta,slack[i]);
			}  
			for(int i=1;i<=n;i++){
				//只对访问过的更新 
				if(ast[i]) la[i]-=dta;
				if(bst[i]) lb[i]+=dta;
			}
		 }
	}
}
void sol(){
	while(cin>>n){
		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++){
				cin>>w[i][j];
			}
		}
		km();
		int ans=0;
		for(int i=1;i<=n;i++){
			ans+=w[match[i]][i];
		}
		cout<<ans<<'\n';
	}
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	sol();
	return 0;
}
