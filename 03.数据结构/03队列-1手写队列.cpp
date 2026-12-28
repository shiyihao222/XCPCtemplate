//=====手写队列=====// 
int q[1000005];
int hh = 0, tt = -1;  // hh: 队头, tt: 队尾
void sol(){
	//入队 
	q[++tt] = x;
	// 出队
	hh++;
	// 队首
	q[hh]
	// 队尾
	q[tt]
	// 是否为空
	hh > tt
	// 队列元素个数
	tt - hh + 1
	// 清空
	hh = 0; tt = -1; 
}
inline void init() {//初始化
	hh = 0;//队头 
	tt = -1;//队尾 
}
inline void push(int x) {//入队 
	q[++tt] = x;
}
inline void pop() {//出队 
	hh++; 
}
inline int top(){//队首 
	return q[hh];
} 
