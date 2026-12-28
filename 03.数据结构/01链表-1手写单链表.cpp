//===== 手写单链表 =====// 
int head,idx;
int e[N],ne[N];
inline void init() { //初始化
	head=-1;
	idx=1;
}
inline void push_front(int x) {//在头节点插入x
	e[idx]=x;
	ne[idx]=head;
	head=idx++;
}
inline void insert(int k, int x) {// 在第k个插入的节点后插入x（k从0开始）
	e[idx]=x;
	ne[idx]=ne[k];
	ne[k]=idx++;
}
inline void erase(int k) {// 删除第k个插入的节点后面的节点
	if(k==0) head=ne[head];		//如果删掉的是头节点 
	else ne[k] = ne[ne[k]];
}
inline void prin() {// 遍历打印
	for (int i = head; ~i; i = ne[i]) cout << e[i] << ' ';
	cout << '\n';
}

