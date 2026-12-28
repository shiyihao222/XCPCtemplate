//=====手写堆=====// 
int n;
int tt=0,idx=0,h[N],kp[N],pk[N];//kp为第k个插入的数在堆中的下标  pk为该下标的数是第几个插入的数
void h_swap(int a,int b){
	swap(kp[pk[a]],kp[pk[b]]);
	swap(pk[a],pk[b]);
	swap(h[a],h[b]);
} 
void up(int x){
	while(x>1&&h[x]<h[x/2]){//如果x不是堆顶并且该节点小于父节点 
		h_swap(x,x/2);
		x=x/2;
	}
}
void down(int x){
	while(true){
		int pox=x;//需要交换的下标 
		if(x*2>tt) return ;//如果x无子节点 
		if(x*2<=tt&&h[pox]>h[x*2]) pox=x*2;//如果存在左子节点		并且当前值大于左子节点 
		if(x*2+1<=tt&&h[pox]>h[x*2+1]) pox=x*2+1;//如果存在右子节点	并且当前值大于右子节点 
		if(pox!=x){//若需交换则堆未维护完 
			h_swap(pox,x);
			x=pox;
		}else{//否则退出 
			return ;
		}
	}
}
void push(int x){//插入一个数 
	h[++tt]=x;
	kp[++idx]=tt;//第idx个插入的下标是tt 
	pk[tt]=idx;//下标为tt的节点是第idx个插入的 
	up(tt); 
}
void pop(){//删除堆顶 
	h_swap(1,tt);//交换堆顶和堆尾	删除堆尾	相当于删除堆顶 
	tt--;
	down(1);
}
void erase(int k){//删除第k个插入的数 
	int pox=kp[k];
	h_swap(pox,tt); 
	tt--;
	up(pox);//堆尾有可能上移也可能下移 
	down(pox);
}
void reh(int k,int x){
	int pox=kp[k];
	h[pox]=x;
	up(pox);
	down(pox);
}
