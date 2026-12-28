//=====并查集-一维相对距离01=====// 
int f[N];
int d[N]; 
//离散化处理 
map<int,int> mp;
int idx=0;
int get(int t){
	if(!mp.count(t)) mp[t]=++idx;
	return mp[t];
}
int find(int t){
	if(t==f[t]){
		return t;
	}else{
		int ft=find(f[t]);
		d[t]=(d[t]^d[f[t]])
		return f[t]=ft;
	}
}
int uni(int x,int y,int v){
	int fx=find(x-1);//距离改点 
	int fy=find(y);
	if(fx==fy){
		if((d[y]^d[x])!=v) return false;
	}else{
		f[fx]=fy;
		d[fx]=(d[y]^d[x])^v;
	}
	return true;
}
