//-----获取二进制某一位-----//
int get_bits(int t){
	//获取所有位 
	vector<int> bit;
	while(t){
		bit.push_back(t&1);
		t>>=1;
	} 
} 
int get_bit(int t,int idx){
	//获取某一位 
	return t>>(idx-1)&1;
}
//-----获取2的k次方-----//
int get(int k){
	return 1<<k;
} 
