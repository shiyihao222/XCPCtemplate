/*给定n个数，选取任意两个数x,y
最大化x|y
对于每一个数查找最优解
从高到底遍历这个数的每个数位
当该数位为0时则倾向选1
当该数为为1时则选0选1都查找选最大的 
*/ 
struct Tire{
	struct tire{
		int son[2],cnt;
	}pool[N];
	int idx=1;
	void insert(int x){
		int p=0;
		for(int i=30;i>=0;--i){
			int t=(x>>i)&1;
			if(!pool[p].son[t]) pool[p].son[t]=++idx;
			p=pool[p].son[t];
		}
	}
	int num_max(int x,int i,int p,int rel){
		if(i==-1) return rel;
		int t=(x>>i)&1;
		if(t==0){
			//如果这一位是0则倾向于选1 
			if(pool[p].son[1]){
				rel|=(1<<i);
				p=pool[p].son[1];
			}else{
				p=pool[p].son[0];
			}
			return num_max(x,i-1,p,rel);
		}else{
			//这一位是1则选0和选1都需要查找 
			int ans=0;
			if(pool[p].son[1]) ans=max(ans,num_max(x,i-1,pool[p].son[1],rel|(1<<i)));
			if(pool[p].son[0]) ans=max(ans,num_max(x,i-1,pool[p].son[0],rel|(1<<i)));
			return ans;
		}
	}
}T;
