//=====最大异或和=====//
struct Tire{
	struct tire{
		int son[2];//存0和1 
	}pool[2000009];
	int idx=1;
	void insert(int x){
		int p=0;
		for(int i=30;i>=0;--i){	//从最高位向低位存 
			int t=(x>>i)&1;		//获取该数的二进制第i位 
			if(!pool[p].son[t]) pool[p].son[t]=++idx;
			p=pool[p].son[t];
		}
	}
	int num_max(int x){
		int p=0,rel=0;
		for(int i=30;i>=0;--i){
			int t=(x>>i)&1;
			if(pool[p].son[t^1]){	//如果存在则继续求最优解 
				rel|=1<<i;
				p=pool[p].son[t^1];
			}else{					//否则更新为已有数 
				p=pool[p].son[t];
			}
		}
		return rel;
	}
}; 
