//=====并查集-到祖节点的距离=====//
/*
有一个划分为 N 列的星际战场，各列依次编号为 1,2,…,N。
有 N 艘战舰，也依次编号为 1,2,…,N，其中第 i 号战舰处于第 i 列。
有 T 条指令，每条指令格式为以下两种之一：
M i j，表示让第 i号战舰所在列的全部战舰保持原有顺序，
 接在第 j 号战舰所在列的尾部。C i j，
 表示询问第 i号战舰与第 j号战舰当前是否处于同一列中，
 如果在同一列中，它们之间间隔了多少艘战舰。
*/
int f[N];
int d[N];//到祖节点的距离
int s[N];//每个并查集的大小 
int find(int t){
	if(t==f[t]){
		return t;
	}else{
		int ft=find(f[t]);
		d[t]+=d[f[t]];//更新到祖节点的距离 
		return f[t]=ft;
	}
} 
void uni(int x,int y){
	//把x所在集合接到y所在集合的后面 
	int fx=find(x);
	int fy=find(y);
	if(fx==fy) return ;
	f[fx]=fy;//更新祖节点 
	d[fx]=s[fy];//到祖节点的距离 
	s[fy]+=s[fx];//更新大小 
} 
