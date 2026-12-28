/*
如果 N = p1^c1 * p2^c2 * ... *pk^ck
约数个数： (c1 + 1) * (c2 + 1) * ... * (ck + 1)
约数之和： (p1^0 + p1^1 + ... + p1^c1) * ... * (pk^0 + pk^1 + ... + pk^ck)
*/ 
//-------试除法求约数-------//
vector<int> get_div(int t){
	vector<int> rel;
	for(int i=1;i<=t/i;i++){
		if(t%i==0){//i是t的一个因子 
			rel.push_back(i);
			if(i!=t/i) rel.push_back(t/i);//如果两个因子不相等
		}
	}
	sort(rel.begin(),rel.end());
	return rel;
} 
//-------约数个数-------//
const int mod = 1e9+7;
map<int,int> prm;//存储分解后的素数及其对应的指数 
long long get_divs(int t){
	//分解质因数 
	for(int i=2;i<=t/i;i++){
		if(t%i==0){
			while(t%i==0){
				prm[i]++;
			}
		}
	}
	if(t!=1) prm[t]++;
	//公式计算个数
	long long rel=1;
	for(auto i:prm){
		rel*=i.second+1;
		rel%=mod;
	} 
	return rel;
} 
//-------约数的和-------//
long long get_divsum(int t){
	//分解质因数 
	for(int i=2;i<=t/i;i++){
		if(t%i==0){
			while(t%i==0){
				prm[i]++;
			}
		}
	}
	if(t!=1) prm[t]++;
	//公式计算和 
	long long rel=1;
	for(auto i:prm){
		int p=i.first,a=i.second;//p为底数 a为指数 
		long long sum=0;
		while(a--) sum=(sum*p+1)%mod;//计算几何级数 
		rel=rel*sum%mod;
	}
	return rel;
} 
