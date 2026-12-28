//===== 手写双链表 =====// 
int idx;                 // 当前可用下标（从 2 开始用，0/1 做哨兵）
int e[N], l[N], r[N];    // e[i]=值, l[i], r[i]
inline void init() {     //初始化
	r[0] = 1;
	l[1] = 0;
	idx = 2;             // 真实数据从 2 开始
}
inline void insert_r(int k, int x) {
	e[idx]=x;
	l[idx]=k,r[idx]=r[k];
    l[r[k]]=idx,r[k]=idx++;
}
inline void insert_l(int k, int x) {
	e[idx]=x;
	l[idx]=l[k],r[idx]=k;
	r[l[k]]=idx,l[k]=idx++;
}
inline void erase(int k) {//删除第k个插入的数 
	r[l[k]] = r[k];
	l[r[k]] = l[k];
}
inline void prin(){
	for(int i=r[0];i!=1;i=r[i]){
		cout<<e[i]<<' ';
	}
	cout<<'\n';
}
