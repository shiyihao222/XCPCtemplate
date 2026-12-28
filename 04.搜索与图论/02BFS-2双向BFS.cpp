/*双向广搜优化搜索过程
开两个map用于记录当前节点到达位置和步数
from记录正搜到达的位置
to记录反搜到达的位置
搜索时需要一次搜索一层中的所有节点 
*/
#include<bits/stdc++.h>
#define PII pair<int,int> 
#define fi first 
#define se second
#define pb push_back
#define PSI pair<string,int>
using namespace std;
int n;
string a,b;
string sa[10],sb[10];
//搜索一层的所有节点 
int extend(queue<PSI> &q,unordered_map<string,int> &from,unordered_map<string,int> &to,string sa[],string sb[]){
	int st=q.front().se;//当前层的步数 
	while(q.size()&&q.front().se==st){//保证只搜索当前层 
		PSI t=q.front();q.pop();
		string s=t.fi;//当前节点字符串 
		for(int i=1;i<=n;i++){ 
			int pox=0;
			while((pox=s.find(sa[i],pox))<s.size()){
				string pre=s; 
				s.replace(pox,sa[i].size(),sb[i]);
				if(to.count(s)){
					return st+1+to[s];
				}
				if(from.count(s)){
					//如果搜索过 
					s=pre;
					pox++;
				}else{
					from[s]=st+1;//标记搜索过 
					q.push({s,st+1});
					s=pre;
					pox++;
				}
			}
		}
	}
	return 0x3f3f3f3f;
}
void bfs(){
	//广搜队列 
	queue<pair<string,int>> qa,qb;
	qa.push({a,0});
	qb.push({b,0});
	//eda为从a开始搜索到达的节点即所用步数 
	unordered_map<string,int> eda,edb;
	eda[a]=0;
	edb[b]=0;
	while(qa.size()&&qb.size()){
		int t=0x3f3f3f3f;
		//启发式搜索选择节点少的搜 
		if(qa.size()<qb.size()){
			t=extend(qa,eda,edb,sa,sb);
		}else{
			t=extend(qb,edb,eda,sb,sa);
		}
		if(t<=10){
			cout<<t;
			return ;
		}else if(t!=0x3f3f3f3f){
			break;
		}
	} 
	cout<<"NO ANSWER!";
}
void sol(){
	cin>>a>>b;
	while(cin>>sa[++n]>>sb[n]);
	if(a==b){
		cout<<0;
		return ;
	}
	bfs();
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	sol();
	return 0;                                
}
/*
abcd xyz
abc xu
ud y
y yz
*/
